#
#
#
#	sudo make install ou sudo make libphelmagtk pour construire et installer la bibliotheque avec un sudo
#	make tests pour construire les fichiers exemples de tests dnas le repertoire tests
#	make testssanslib pour construire les fichiers exemples de tests sans le fichier libphelmagtk.a, mais
#	avec les fichiers *.o dans le repertoire bin
#
OBJDIR=obj
SRCDIR=src
INCLUDEDIR=include
EXEDIR=bin
TESTSDIR=tests

# MacOS port
CFLAGS= -c -g -I ../include -Iinclude -I /opt/local/include -I /opt/local/include/gtk-3.0/ -I /opt/local/include/glib-2.0/ -I /opt/local/lib/glib-2.0/include/ -I /opt/local/include/pango-1.0/ -I /opt/local/include/cairo/ -I /opt/local/include/gdk-pixbuf-2.0/ -I /opt/local/include/atk-1.0/
LDFLAGS=-L /opt/local/lib -lX11 -lgtk-3 -lglib-2.0  -lcairo -lpango-1.0 -lgdk_pixbuf-2.0 -lgdk-3 -latk-1.0 -lgdk-3 -pthread -lgtk-3 -lgdk-3 -latk-1.0 -lgio-2.0 -lpangoft2-1.0 -lgdk_pixbuf-2.0 -lpangocairo-1.0 -lcairo -lpango-1.0 -lfreetype -lfontconfig -lgobject-2.0 -lgmodule-2.0 -lgthread-2.0 -lglib-2.0 -lsndfile -lportaudio

# MacOS brew
#CFLAGS= -c -g  -I ../include -Iinclude  -I/usr/local/include/gtk-3.0/ -I/usr/local/include/glib-2.0/ -I/usr/local/lib/glib-2.0/include/  -I/usr/local/include/pango-1.0/ -I/usr/local/include/harfbuzz -I/usr/local/include/cairo/ -I/usr/local/include/gdk-pixbuf-2.0/ -I/usr/local/include/atk-1.0/
#-I/usr/local/include
#LDFLAGS=-L /usr/local/lib -lX11 -lgtk-3 -lglib-2.0  -lcairo -lpango-1.0 -lgdk_pixbuf-2.0 -lgdk-3 -latk-1.0 -lgdk-3 -pthread -lgtk-3 -lgdk-3 -latk-1.0 -lgio-2.0 -lpangoft2-1.0 -lgdk_pixbuf-2.0 -lpangocairo-1.0 -lcairo -lpango-1.0 -lfreetype -lfontconfig -lgobject-2.0 -lgmodule-2.0 -lgthread-2.0 -lglib-2.0 -lsndfile -lportaudio


# Linux (dont machine virtuelle phelma)
CFLAGS=-c -g `pkg-config --cflags gtk+-3.0` -I ../include -Iinclude
LDFLAGS=`pkg-config --libs gtk+-3.0` -lm -lsndfile -lportaudio


LIBSRC=$(wildcard $(SRCDIR)/*.c)
LIBOBJ= $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o, $(LIBSRC))

TESTSRC=$(wildcard $(TESTSDIR)/*.c)
TESTOBJ= $(patsubst $(TESTSDIR)/%.c,$(OBJDIR)/%.o, $(TESTSRC))
TESTAVECLIBEXE=$(patsubst $(TESTSDIR)/%.c,$(TESTSDIR)/%, $(TESTSRC))
TESTEXE=$(patsubst $(TESTSDIR)/%.c,$(EXEDIR)/%, $(TESTSRC))
TESTSAVECLIBOBJ= $(patsubst $(TESTSDIR)/%.c,$(TESTSDIR)/%.o, $(TESTSRC))


CC=gcc
#vpath %.o obj

install: libphelmagtk

libphelmagtk:$(LIBOBJ)
	ar rv $@.a $^
	cp $@.a /usr/local/lib
	cp $(INCLUDEDIR)/* /usr/local/include
	make clean

testssanslib: $(TESTOBJ)
	make $(TESTEXE)

tests: $(TESTSAVECLIBOBJ)
	cd tests && make tests

#pour compiler avec audio :
#   make audio

$(EXEDIR)/% : $(OBJDIR)/%.o $(LIBOBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

$(OBJDIR)/%.o: src/%.c $(INCLUDEDIR)/phgtk.h $(INCLUDEDIR)/phaudio.h
	$(CC) $(CFLAGS) $< $(PH_AUDIO) -o $@
#
$(OBJDIR)/%.o: tests/%.c $(INCLUDEDIR)/phgtk.h $(INCLUDEDIR)/phaudio.h
	$(CC) $(CFLAGS) $< $(PH_AUDIO) -o $@


clean:
ifdef OBJDIR
		rm -f $(OBJDIR)/*.o
endif
ifdef EXEDIR
		rm -rf $(EXEDIR)/*
endif
