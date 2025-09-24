# Makefile
# Carlos Schober
# Project Sentence

CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra
# LDFLAGS  = -g3 

AI: main.o Storage.o
	${CXX} -o AI main.o Storage.o

main.o: main.cpp Storage.h
	${CXX} ${CXXFLAGS} -c main.cpp

unit_test: unit_test.o Storage.o
	${CXX} -o unit_test unit_test.o Storage.o

unit_test.o: unit_test.cpp Storage.h
	${CXX} ${CXXFLAGS} -c unit_test.cpp

Storage.o: Storage.cpp Storage.h
	${CXX} ${CXXFLAGS} -c Storage.cpp

# Optional: Add a clean function
