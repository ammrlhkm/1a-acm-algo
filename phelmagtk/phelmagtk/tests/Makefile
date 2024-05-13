
# MacOS port
CFLAGS= -c -g -I ../include -Iinclude -I /opt/local/include -I /opt/local/include/gtk-3.0/ -I /opt/local/include/glib-2.0/ -I /opt/local/lib/glib-2.0/include/ -I /opt/local/include/pango-1.0/ -I /opt/local/include/cairo/ -I /opt/local/include/gdk-pixbuf-2.0/ -I /opt/local/include/atk-1.0/
LDFLAGS=-L /opt/local/lib -lX11 -lgtk-3 -lglib-2.0  -lcairo -lpango-1.0 -lgdk_pixbuf-2.0 -lgdk-3 -latk-1.0 -lgdk-3 -pthread -lgtk-3 -lgdk-3 -latk-1.0 -lgio-2.0 -lpangoft2-1.0 -lgdk_pixbuf-2.0 -lpangocairo-1.0 -lcairo -lpango-1.0 -lfreetype -lfontconfig -lgobject-2.0 -lgmodule-2.0 -lgthread-2.0 -lglib-2.0 -lsndfile -lportaudio -lphelmagtk

# MacOS brew
#CFLAGS= -c -g  -I ../include -Iinclude  -I/usr/local/include/gtk-3.0/ -I/usr/local/include/glib-2.0/ -I/usr/local/lib/glib-2.0/include/  -I/usr/local/include/pango-1.0/ -I/usr/local/include/harfbuzz -I/usr/local/include/cairo/ -I/usr/local/include/gdk-pixbuf-2.0/ -I/usr/local/include/atk-1.0/
#-I/usr/local/include
#LDFLAGS=-L /usr/local/lib -lX11 -lgtk-3 -lglib-2.0  -lcairo -lpango-1.0 -lgdk_pixbuf-2.0 -lgdk-3 -latk-1.0 -lgdk-3 -pthread -lgtk-3 -lgdk-3 -latk-1.0 -lgio-2.0 -lpangoft2-1.0 -lgdk_pixbuf-2.0 -lpangocairo-1.0 -lcairo -lpango-1.0 -lfreetype -lfontconfig -lgobject-2.0 -lgmodule-2.0 -lgthread-2.0 -lglib-2.0 -lsndfile -lportaudio


# Linux (dont machine virtuelle phelma)
CFLAGS=-c -g `pkg-config --cflags gtk+-3.0` -I ../include -Iinclude
LDFLAGS=-lphelmagtk `pkg-config --libs gtk+-3.0` -lm -lsndfile -lportaudio


TESTSRC=$(wildcard *.c)
TESTOBJ= $(patsubst %.c,%.o, $(TESTSRC))
TESTEXE=$(patsubst %.c,%, $(TESTSRC))
CC=gcc


tests: $(TESTOBJ)
	make $(TESTEXE)
#pour compiler avec audio :
#   make audio

% : %.o
	$(CC) -o $@ $^ $(LDFLAGS)

clean:
	rm -f *.o
	rm $(TESTEXE)
