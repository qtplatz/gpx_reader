GPX_READER = "../../build-Darwin-arm64/gpx_reader.release/bin/gpx_reader"

TODAY ?= $(shell date "+%Y-%m-%d")
#DATA := 2026-03-29-083805

GPX  := $(firstword $(wildcard ../data/${TODAY}-*-Outdoor\ Running-WorkOutDoors.gpx))
DATA := $(shell printf '%s\n' "${GPX}" | sed -E 's|.*/([0-9]{4}-[0-9]{2}-[0-9]{2}-[0-9]{6}).*|\1|')

all: workout_${DATA}.pdf

open:
	open workout_${DATA}.pdf

workout_${DATA}.tex: workout.gnuplot output.txt
	@gnuplot -c $< $@ "output.txt"

output.txt: ../data/${DATA}-Outdoor\ Running-WorkOutDoors.gpx
	${GPX_READER} "$<" > $@

clean:
	rm -f *.txt *.eps *.out *.aux *.log *-eps-converted-to.pdf *.tex *~ \#*

echo:
	@echo "GPX="${GPX}
	@echo "DATA="${DATA}

veryclean: clean
	rm -f *-eps-converted-to.pdf

%.pdf: %.tex ; pdflatex $<
