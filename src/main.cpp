
#include <boost/program_options.hpp>
#include <pugixml.hpp>
#include <iostream>
#include <format>
#include <tuple>

namespace po = boost::program_options;

int
main(int argc, char *argv[])
{
    po::variables_map vm;
    po::options_description description( "adimport" );
    {
        description.add_options()
            ( "help,h",      "Display this help message" )
            ( "args",            po::value< std::vector< std::string > >(),  "input files" )
            ( "output,o",        po::value< std::string >()->default_value( "output.adfs" ), "import from text file to adfs" )
            ( "endian",     "Host endian check" )
            ( "cvparam",     "List all cvParam" )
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
            if ( auto trk = doc.select_node( "./gpx/trk" ) ) {
                auto trkpts = trk.node().select_nodes( "./trkseg/trkpt" );

                std::cout << std::format( "#total {} track points", trkpts.size() ) << std::endl;
                std::cout << "#lat,\tlon,\ttime,\tele,\thAcc,\tvAcc,\t,hr,\t,course,\tcad,\t" << std::endl;

                for ( const auto& trkpt: trkpts ) {

                    auto lat = trkpt.node().attribute("lat").as_double();
                    auto lon = trkpt.node().attribute("lon").as_double();
                    auto time = trkpt.node().select_node( "time" ).node().text().as_string();
                    auto ele = trkpt.node().select_node( "ele" ).node().text().as_double();

                    auto track = std::make_tuple( lat, lon, time, ele );
                    constexpr const size_t N = std::tuple_size< decltype( track ) >::value;

                    std::tuple< double, double, int, double, int > ext { 0, 0, 0, 0, 0 };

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

                        auto a = std::tuple_cat( track, ext );

                        std::cout << std::apply( [&](auto... pack) {
                            return std::format("{},\t{},\t{},\t{},\t{},\t{},\t{},\t{},\t{}", pack...);
                        }, a ) << std::endl;
                    }
                }
            }
        }
    }

    return 0;
}
