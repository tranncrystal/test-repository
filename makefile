all: booktitles

booktitles: booktitles.o
	g++ -o booktitles booktitles.o -lxml2

booktitles.o: booktitles.cpp
	g++ -c booktitles.cpp -I/usr/include/libxml2

clean:
	rm booktitles.o booktitles
