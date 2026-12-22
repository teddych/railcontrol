ifeq ("$(wildcard .git)", "")
RAILCONTROL_VERSION=$(shell cat VERSION_RAILCONTROL | sed s/v//)
GIT_HASH=$(shell cat VERSION_GIT_HASH)
GIT_TIMESTAMP=$(shell cat VERSION_GIT_TIMESTAMP)
GIT_DIRTY=0
else
.PHONY: Version.cpp
RAILCONTROL_VERSION=$(shell git describe --tags --abbrev=0 | sed s/v//)
GIT_HASH=$(shell git log -1 --format=%H)
GIT_TIMESTAMP=$(shell git log -1 --format=%at)
GIT_DIRTY=$(shell git status -s | wc -l)
endif

CXXFLAGS=-I. -g -O2 -Wall -Wextra -pedantic -Werror -Wno-missing-braces -std=c++11 -D_GNU_SOURCE -DHTML_DATA_PATH=\"./html\"
CXXFLAGSAMALGAMATION=-I. -g -O2 -Wall -Wextra -pedantic -Werror -Wno-missing-braces -std=c++11
LDFLAGS=-g
LIBS=-lpthread -ldl -lsqlite3 -lz
LIBSAMALGAMATION=-lpthread -ldl -lsqlite3 -lz

TMPDIR=/tmp/RailControl
TMPDIRCYGWIN=/RailControl

CXXOBJ= $(patsubst %.cpp,%.o,$(sort Version.cpp $(wildcard *.cpp)) $(wildcard Server/Web/*.cpp Server/CS2/*.cpp Server/Z21/*.cpp DataModel/*.cpp Hardware/*.cpp Hardware/Protocols/*.cpp Logger/*.cpp Network/*.cpp Storage/*.cpp Utils/*.cpp))
OBJ=$(CXXOBJ)

SOURCE_DATE_EPOCH?=$(shell date +%s)

all: railcontrol

railcontrol: $(OBJ)
	$(CXX) $(LDFLAGS) $(OBJ) -o $@ $(LIBS)

noupdatecheck: CXXFLAGS += -DNOUPDATECHECK
noupdatecheck: railcontrol

strip: railcontrol
	strip railcontrol

dist: railcontrol
	strip railcontrol
	mkdir $(TMPDIR)
	cp -r \
		html \
		railcontrol.conf.dist \
		railcontrol \
		$(TMPDIR)
	( cd $(TMPDIR)/.. && tar cvJf railcontrol.`date +"%Y%m%d"`.tar.xz RailControl/* )
	rm -r $(TMPDIR)

dist-cygwin: railcontrol
	strip railcontrol.exe
	mkdir $(TMPDIRCYGWIN)
	cp -r \
		/cygdrive/c/Windows/SYSTEM32/ntdll.dll \
		/cygdrive/c/Windows/system32/KERNELBASE.dll \
		/cygdrive/c/Windows/system32/kernel32.dll \
		/usr/bin/cyggcc_s-seh-1.dll \
		/usr/bin/cygwin1.dll \
		/usr/bin/cygstdc++-6.dll \
		/usr/bin/cygsqlite3-0.dll \
		/usr/bin/cygz.dll \
		/usr/bin/cygintl-8.dll \
		/usr/bin/cygiconv-2.dll \
		html \
		railcontrol.conf.dist \
		railcontrol.exe \
		$(TMPDIRCYGWIN)
	zip -9 railcontrol.windows.`date +"%Y%m%d"`.zip $(TMPDIRCYGWIN)/* $(TMPDIRCYGWIN)/html/*
	rm -r $(TMPDIRCYGWIN)

amalgamation.cpp:
	./amalgamation.bash

amalgamation: amalgamation.o Version.cpp
	$(CXX) -g amalgamation.o -o railcontrol $(LIBSAMALGAMATION)
	strip railcontrol
	rm -f amalgamation.o
	rm -f amalgamation.cpp

Version.o: Version.cpp Version.h
	$(CXX) $(CXXFLAGS) -c -o $@ $<

%.o: %.cpp *.h DataModel/*.h Hardware/*.h Hardware/Protocols/*.h Logger/*.h Network/*.h Storage/*.h Utils/*.h Server/Web/*.h Server/CS2/*.h Server/Z21/*.h
	$(CXX) $(CXXFLAGS) -c -o $@ $<

.PHONY: clean
clean:
	rm -f *.o DataModel/*.o Hardware/*.o Hardware/Protocols/*.o Logger/*.o Network/*.o Storage/*.o Utils/*.o Server/Web/*.o Server/CS2/*.o Server/Z21/*.o
	rm -f railcontrol
	rm -f Documentation/de/index.html Documentation/en/index.html Documentation/es/index.html
	rm -rf doc

test:
	pytest -vv

tools:
	make -C tools

Version.cpp: Version.cpp.in VERSION_RAILCONTROL VERSION_GIT_HASH VERSION_GIT_TIMESTAMP
	sed -e s/@COMPILE_TIMESTAMP@/$(SOURCE_DATE_EPOCH)/ \
	    -e s/@GIT_HASH@/$(GIT_HASH)/ \
	    -e s/@GIT_TIMESTAMP@/$(GIT_TIMESTAMP)/ \
	    -e "s/@GIT_DIRTY@/$(GIT_DIRTY)/" \
	    -e s/@RAILCONTROL_VERSION@/$(RAILCONTROL_VERSION)/ \
	    < $< > $@

DOC_DE=Documentation/de/index.md \
           Documentation/de/supported_controls.md \
           Documentation/de/support.md \
           Documentation/de/install.md \
           Documentation/de/start_stop.md \
           Documentation/de/main_functions.md \
           Documentation/de/general-settings.md \
           Documentation/de/programmer.md \
           Documentation/de/config-controls.md \
           Documentation/de/supported_controls.md \
           Documentation/de/control-cc-schnitte.md \
           Documentation/de/control-twincenter.md \
           Documentation/de/control-hsi88.md \
           Documentation/de/control-cs2-tcp.md \
           Documentation/de/control-cs2-udp.md \
           Documentation/de/control-6051.md \
           Documentation/de/control-opendcc-z1.md \
           Documentation/de/control-z21.md \
           Documentation/de/control-mastercontrol.md \
           Documentation/de/control-mastercontrol2.md \
           Documentation/de/control-redbox.md \
           Documentation/de/control-intellibox.md \
           Documentation/de/control-rs232-usb.md \
           Documentation/de/config-locomotives.md \
           Documentation/de/config-multipleunits.md \
           Documentation/de/config-layers.md \
           Documentation/de/config-tracks.md \
           Documentation/de/config-groups.md \
           Documentation/de/config-switches.md \
           Documentation/de/config-signals.md \
           Documentation/de/config-accessories.md \
           Documentation/de/config-routes.md \
           Documentation/de/config-feedbacks.md \
           Documentation/de/config-texts.md \
           Documentation/de/config-counter.md \
           Documentation/de/automatic.md \
           Documentation/de/support.md \
           Documentation/de/legal_notice.md

DOC_EN=Documentation/en/index.md \
           Documentation/en/supported_controls.md \
           Documentation/en/support.md \
           Documentation/en/install.md \
           Documentation/en/start_stop.md \
           Documentation/en/main_functions.md \
           Documentation/en/general-settings.md \
           Documentation/en/programmer.md \
           Documentation/en/config-controls.md \
           Documentation/en/supported_controls.md \
           Documentation/en/control-cc-schnitte.md \
           Documentation/en/control-twincenter.md \
           Documentation/en/control-hsi88.md \
           Documentation/en/control-cs2-tcp.md \
           Documentation/en/control-cs2-udp.md \
           Documentation/en/control-6051.md \
           Documentation/en/control-opendcc-z1.md \
           Documentation/en/control-z21.md \
           Documentation/en/control-mastercontrol.md \
           Documentation/en/control-mastercontrol2.md \
           Documentation/en/control-redbox.md \
           Documentation/en/control-intellibox.md \
           Documentation/en/control-rs232-usb.md \
           Documentation/en/config-locomotives.md \
           Documentation/en/config-multipleunits.md \
           Documentation/en/config-layers.md \
           Documentation/en/config-tracks.md \
           Documentation/en/config-groups.md \
           Documentation/en/config-switches.md \
           Documentation/en/config-signals.md \
           Documentation/en/config-accessories.md \
           Documentation/en/config-routes.md \
           Documentation/en/config-feedbacks.md \
           Documentation/en/config-texts.md \
           Documentation/en/config-counter.md \
           Documentation/en/automatic.md \
           Documentation/en/support.md \
           Documentation/en/legal_notice.md

DOC_ES=Documentation/es/index.md \
           Documentation/es/supported_controls.md \
           Documentation/es/support.md \
           Documentation/es/install.md \
           Documentation/es/start_stop.md \
           Documentation/es/main_functions.md \
           Documentation/es/general-settings.md \
           Documentation/es/programmer.md \
           Documentation/es/config-controls.md \
           Documentation/es/supported_controls.md \
           Documentation/es/control-cc-schnitte.md \
           Documentation/es/control-twincenter.md \
           Documentation/es/control-hsi88.md \
           Documentation/es/control-cs2-tcp.md \
           Documentation/es/control-cs2-udp.md \
           Documentation/es/control-6051.md \
           Documentation/es/control-opendcc-z1.md \
           Documentation/es/control-z21.md \
           Documentation/es/control-mastercontrol.md \
           Documentation/es/control-mastercontrol2.md \
           Documentation/es/control-redbox.md \
           Documentation/es/control-intellibox.md \
           Documentation/es/control-rs232-usb.md \
           Documentation/es/config-locomotives.md \
           Documentation/es/config-multipleunits.md \
           Documentation/es/config-layers.md \
           Documentation/es/config-tracks.md \
           Documentation/es/config-groups.md \
           Documentation/es/config-switches.md \
           Documentation/es/config-signals.md \
           Documentation/es/config-accessories.md \
           Documentation/es/config-routes.md \
           Documentation/es/config-feedbacks.md \
           Documentation/es/config-texts.md \
           Documentation/es/config-counter.md \
           Documentation/es/automatic.md \
           Documentation/es/support.md \
           Documentation/es/legal_notice.md

DOCDATA=Documentation/index.html \
        Documentation/menu_accessory.png \
        Documentation/menu_booster.png \
        Documentation/menu_control.png \
        Documentation/menu_counter.png \
        Documentation/menu_feedback.png \
        Documentation/menu_fullscreen.png \
        Documentation/menu_group.png \
        Documentation/menu_layer.png \
        Documentation/menu_loco.png \
        Documentation/menu_menu.png \
        Documentation/menu_multipleunit.png \
        Documentation/menu_program.png \
        Documentation/menu_quit.png \
        Documentation/menu_route.png \
        Documentation/menu_settings.png \
        Documentation/menu_signalgreen.png \
        Documentation/menu_signal.png \
        Documentation/menu_signalred.png \
        Documentation/menu_stop.png \
        Documentation/menu_switch.png \
        Documentation/menu_text.png \
        Documentation/menu_track.png \
        Documentation/style.css

PANDOC_OPTS=--toc --toc-depth=2 \
            --standalone \
            --css=../style.css \
            --template=Documentation/template.html

DOCDATA_DE=$(wildcard Documentation/de/*.png)
DOCDATA_EN=$(wildcard Documentation/en/*.png)
DOCDATA_ES=$(wildcard Documentation/es/*.png)

OUTPUT_HTML=doc
OUTPUT_HTML_DE_INDEX=$(OUTPUT_HTML)/de/index.html
OUTPUT_HTML_EN_INDEX=$(OUTPUT_HTML)/en/index.html
OUTPUT_HTML_ES_INDEX=$(OUTPUT_HTML)/es/index.html

# The directory $(OUTPUT_HTML) itself must not be a target, because its name
# collides with the phony target doc. It is created as parent by mkdir -p.
OUTPUT_DIRS=$(OUTPUT_HTML)/de $(OUTPUT_HTML)/en $(OUTPUT_HTML)/es

# Stamp files: all modified files of a directory are copied with a single cp
STAMP_DOCDATA=$(OUTPUT_HTML)/.docdata.stamp
STAMP_DOCDATA_DE=$(OUTPUT_HTML)/de/.docdata.stamp
STAMP_DOCDATA_EN=$(OUTPUT_HTML)/en/.docdata.stamp
STAMP_DOCDATA_ES=$(OUTPUT_HTML)/es/.docdata.stamp

.PHONY: doc docdata doc-de doc-en doc-es clean-doc

# Complete HTML documentation
doc: docdata doc-de doc-en doc-es

# Common assets (CSS, icons, language selection)
docdata: $(STAMP_DOCDATA)

# Each output directory is created only once (order-only prerequisite)
$(OUTPUT_DIRS):
	mkdir -p $@

# $? contains only the files that are newer than the stamp file
$(STAMP_DOCDATA): $(DOCDATA) | $(OUTPUT_DIRS)
	$(if $?,cp $? $(OUTPUT_HTML)/)
	touch $@

$(STAMP_DOCDATA_DE): $(DOCDATA_DE) | $(OUTPUT_HTML)/de
	$(if $?,cp $? $(OUTPUT_HTML)/de/)
	touch $@

$(STAMP_DOCDATA_EN): $(DOCDATA_EN) | $(OUTPUT_HTML)/en
	$(if $?,cp $? $(OUTPUT_HTML)/en/)
	touch $@

$(STAMP_DOCDATA_ES): $(DOCDATA_ES) | $(OUTPUT_HTML)/es
	$(if $?,cp $? $(OUTPUT_HTML)/es/)
	touch $@

# Documentation of a single language including its screenshots
doc-de: docdata $(STAMP_DOCDATA_DE) $(OUTPUT_HTML_DE_INDEX)
doc-en: docdata $(STAMP_DOCDATA_EN) $(OUTPUT_HTML_EN_INDEX)
doc-es: docdata $(STAMP_DOCDATA_ES) $(OUTPUT_HTML_ES_INDEX)

$(OUTPUT_HTML_DE_INDEX): $(DOC_DE) Documentation/de/metadata.yaml Documentation/template.html | $(OUTPUT_HTML)/de
	pandoc $(PANDOC_OPTS) --metadata-file=Documentation/de/metadata.yaml --output=$@ $(DOC_DE)

$(OUTPUT_HTML_EN_INDEX): $(DOC_EN) Documentation/en/metadata.yaml Documentation/template.html | $(OUTPUT_HTML)/en
	pandoc $(PANDOC_OPTS) --metadata-file=Documentation/en/metadata.yaml --output=$@ $(DOC_EN)

$(OUTPUT_HTML_ES_INDEX): $(DOC_ES) Documentation/es/metadata.yaml Documentation/template.html | $(OUTPUT_HTML)/es
	pandoc $(PANDOC_OPTS) --metadata-file=Documentation/es/metadata.yaml --output=$@ $(DOC_ES)

clean-doc:
	rm -rf $(OUTPUT_HTML)
