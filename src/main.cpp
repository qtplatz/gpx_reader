
#include "iso8601.hpp"
#include "date_time.hpp"
#include <boost/program_options.hpp>
#include <pugixml.hpp>
#include <chrono>
#include <cmath>
#include <format>
#include <iostream>
#include <tuple>

namespace po = boost::program_options;
using namespace adportable;

namespace {
    class haversine {
        std::tuple< double, double > prev_coord_;
        double distance_;
        constexpr static const double R = 6371000;
        enum { lat, lon };
    public:
        haversine( double lat = 0, double lon = 0) : prev_coord_( lat, lon )
                                                   , distance_(0){}

        std::pair<double, double>
        operator()( std::tuple< double, double >&& coord ) { // lat, lon, ele
            double dLat = (std::get<lat>(coord) - std::get<lat>(prev_coord_)) * M_PI / 180.0;
            double dLon = (std::get<lon>(coord) - std::get<lon>(prev_coord_)) * M_PI / 180.0;

            double a = sin(dLat/2) * sin(dLat/2) +
                std::cos(std::get<lat>(prev_coord_) * M_PI / 180.0) * std::cos(std::get<lat>(coord) * M_PI / 180.0) *
                std::sin(dLon/2) * std::sin(dLon/2);
            double c = 2 * std::atan2(sqrt(a), std::sqrt(1-a));
            prev_coord_ = std::move( coord );
            distance_ += R * c;
            return {R * c, distance_};
        }
    };
}

int
main(int argc, char *argv[])
{
    po::variables_map vm;
    po::options_description description( "adimport" );
    {
        description.add_options()
            ( "help,h",      "Display this help message" )
            ( "args",            po::value< std::vector< std::string > >(),  "input files" )
            ;
        po::positional_options_description p;
        p.add( "args",  -1 );
        po::store( po::command_line_parser( argc, argv ).options( description ).positional(p).run(), vm );
        po::notify(vm);
    }

    if ( vm.count( "help" ) || not vm.count( "args") ) {
        std::cout << description;
        return 0;
    }

    for ( auto file: vm[ "args" ].as< std::vector< std::string > >() ) {
        pugi::xml_document doc;
        if ( auto result = doc.load_file( file.c_str() ) ) {

            if ( auto node = doc.select_node( "/gpx" ) ) {
                std::cout << "#Creator: " << node.node().attribute("creator").as_string() << std::endl;
            }

            size_t t0 = 0;
            std::chrono::system_clock::time_point tp0;
            haversine hsine;
            if ( auto trk = doc.select_node( "./gpx/trk" ) ) {
                auto trkpts = trk.node().select_nodes( "./trkseg/trkpt" );

                std::cout << std::format( "#total {} track points", trkpts.size() ) << std::endl;
                std::cout << "#lat,\tlon,\ttime,\telapsed_time,\tele,\thAcc,\tvAcc,\t,hr,\t,course,\tcad,\tdistance,\ttravelled" << std::endl;

                for ( const auto& trkpt: trkpts ) {

                    auto lat = trkpt.node().attribute("lat").as_double();
                    auto lon = trkpt.node().attribute("lon").as_double();
                    auto time = trkpt.node().select_node( "time" ).node().text().as_string();
                    auto ele = trkpt.node().select_node( "ele" ).node().text().as_double();

                    std::chrono::system_clock::time_point tp;
                    size_t elapsed_time = 0;
                    if ( auto tp_ = iso8601::parse( time, time + std::strlen(time) ) ) {
                        tp = std::chrono::time_point_cast< std::chrono::seconds >(*tp_);
                        if ( tp0 == std::chrono::system_clock::time_point{} ) {
                            tp0 = tp;
                            hsine = haversine( {lat, lon} );
                        }
                        elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(tp - tp0).count();
                    }

                    auto track = std::make_tuple( lat, lon, date_time::to_iso<std::chrono::seconds>(tp), elapsed_time, ele );
                    constexpr const size_t N = std::tuple_size< decltype( track ) >::value;

                    std::tuple< double, double, int, double, int, double, double > ext { 0, 0, 0, 0, 0, 0, 0 };

                    if ( auto extention = trkpt.node().select_node("./extensions/gpxtpx:TrackPointExtension") ) {

                        if ( auto hAcc = extention.node().select_node("gpxtpx:hAcc") ) {
                            std::get<0>(ext) = hAcc.node().text().as_double();
                        }
                        if ( auto vAcc = extention.node().select_node("gpxtpx:vAcc") ) {
                            std::get<1>(ext) = vAcc.node().text().as_double();
                        }
                        if ( auto hr = extention.node().select_node("gpxtpx:hr") ) {
                            std::get<2>(ext) = hr.node().text().as_int();
                        }
                        if ( auto course = extention.node().select_node("gpxtpx:course") ) {
                            std::get<3>(ext) = course.node().text().as_double();
                        }
                        if ( auto cad = extention.node().select_node("gpxtpx:cad") ) {
                            std::get<4>(ext) = cad.node().text().as_int();
                        }

                        auto [d1,d2] = hsine( {std::get<0>(track), std::get<1>(track)} );
                        std::get<5>(ext) = d1;  // distance from previous point
                        std::get<6>(ext) = d2;  // distance-travelled

                        auto a = std::tuple_cat( track, ext );

                        std::cout << std::apply( [&](auto... pack) {
                            return std::format("{},\t{},\t\"{}\",\t{},\t{},\t{},\t{},\t{},\t{},\t{},\t{},\t{}", pack...);
                        }, a ) << std::endl;
                    }
                }
            }
        }
    }

    return 0;
}
