CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

SOURCES = src/main.cpp src/Person.cpp src/Book.cpp src/Member.cpp src/Library.cpp

library_management: $(SOURCES) include/Person.h include/Book.h include/Member.h include/Library.h
	$(CXX) $(CXXFLAGS) -o library_management $(SOURCES)

clean:
	rm -f library_management
