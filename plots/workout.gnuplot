set terminal epslatex size 11.7*1.4,8.3*1.0 in color colortext standalone header \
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
set datafile missing "nan"

set xlabel "Latitude"
set ylabel "Longitude"
set zlabel "Elevation (m)"

set palette defined (0 "blue", 100 "green", 120 "red", 145 "magenta")
set cbrange [40:*]

splot FILE using 1:2:5:8 with lines palette lw 2 title "Run Profile"

set xlabel "Time (seconds)"
set ylabel "Elevation (m)"
set y2tics
set y2label "Cadence (spm)

stats FILE using 4:5 nooutput name "ELE"
stats FILE using 4:10 nooutput name "CAD"

unset title
plot FILE using 4:5 with lines title sprintf('Elevation $\overline{m}=%g$', ELE_mean_y) \
     , FILE using 4:10 with lines lw 5 axes x1y2 title sprintf( 'Cadence $\overline{m}=%.4g$', CAD_mean_y )

stats FILE using ($8==0?1/0:$12):8 nooutput name "HR"

set y2label "Hart rate (bpm)"
set xlabel "Distance travelled (m)"

plot FILE using 12:5 with lines title "Elevation" \
     , FILE using ($8==0?1/0:$12):8:8 with lines palette lw 5 axes x1y2 title sprintf( 'Heart rate $\overline{m}=%.4g$', HR_mean_y )

stats FILE using ($13>8?1/0:$12):13 nooutput name "PACE"

set xlabel "Distance travelled (m)"
set y2label 'Pace (\si{\minute\per\kilo\meter})'
set y2range [15:2]
#set logscale y2
plot FILE using 12:5 with lines title 'Elevation' \
     , FILE using 12:13 with lines lw 5 axes x1y2 title sprintf('Pace (\si{\minute\per\kilo\meter}) $\overline{m}=%.3g$', PACE_mean_y)
