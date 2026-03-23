set terminal epslatex size 11.7*1.5,8.3 in color colortext standalone header \
"\\usepackage{graphicx}\n\\usepackage{amsmath}\n\\usepackage[version=3]{mhchem}\n\
\\usepackage[separate-uncertainty=true]{siunitx}\n\\DeclareSIUnit\\count{c}\n\
\\sisetup{retain-explicit-plus,inter-unit-product=\\ensuremath{{\\cdot}}}"

set output ARG1
FILE=ARG2

set border 3 front ls 101 lw 4 lc "black"
set tics nomirror out scale 0.75

set datafile separator ",|"
set multiplot layout 2,2 columnsfirst
#set lmargin screen 0.12

set title "Elevation Profile colored by Heart Rate"
set xlabel "Latitude"
set ylabel "Longitude"
set zlabel "Elevation (m)"

set palette defined (0 "blue", 100 "green", 120 "red", 145 "magenta")
set cbrange [40:*]

splot FILE using 1:2:5:8 with lines palette lw 2 title "Run Profile"

set xlabel "Time (seconds)"
set ylabel "Elevation (m)"
set y2tics
set y2label "Hart rate (bpm)"

unset title
plot FILE using 4:5 with lines title "Elevation" \
     , FILE using ($8==0?1/0:$4):8:8 with lines palette lw 5 axes x1y2 title "Hart rate"

set xlabel "Distance travelled (m)"
plot FILE using 12:5 with lines title "Elevation" \
     , FILE using ($8==0?1/0:$12):8:8 with lines palette lw 5 axes x1y2 title "Hart rate"

set xlabel "Distance travelled (m)"
set y2label 'Pace (\si{\minute\per\kilo\meter})'
set y2range [15:2]
#set logscale y2
plot FILE using 12:5 with lines title 'Elevation' \
     , FILE using 12:13:8 with lines palette lw 5 axes x1y2 title 'Pace \si{\minute\per\kilo\meter}'
