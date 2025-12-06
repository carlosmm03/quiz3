test.exe: *.cxx
	g++ *.cxx -o test.exe

clean:
	rm -f test.exe