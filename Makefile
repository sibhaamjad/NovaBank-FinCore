# =====================================================================
#  NovaBank FinCore - Makefile
#  Course  : Object-Oriented Programming & Data Structures (C++)
#  Students: Sibha Amjad | Wajeeha Nasir
#  Section : FT 3A
# =====================================================================
#  USAGE (run these in the folder that contains the .cpp files):
#     make          build the program        -> creates ./fincore
#     make run      build, then run it
#     make asan     build with AddressSanitizer + run (memory check)
#     make valgrind build normally, then run under valgrind (Linux)
#     make clean    delete everything that make created
#     make help     print this list
# =====================================================================

# Compiler and flags required by the handout:
#   -std=c++11  : C++11 standard
#   -Wall -Wextra : show all warnings (code must compile with none)
CXX      = g++
CXXFLAGS = -std=c++11 -Wall -Wextra

# Name of the final program
TARGET   = fincore

# Every .cpp file in this folder is found automatically, so nothing
# needs editing when a new source file is added.
SRCS     = $(wildcard *.cpp)
# Object files: Account.cpp -> Account.o, and so on
OBJS     = $(SRCS:.cpp=.o)

# Default target (what plain "make" does)
all: $(TARGET)

# Link all object files into the final program
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile one .cpp file into one .o file
# $< = the .cpp file, $@ = the .o file being made
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Build and run
run: $(TARGET)
	./$(TARGET)

# Memory check with AddressSanitizer (+ undefined-behaviour checks).
# A clean run prints no error report. Use this output as evidence.
asan:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -o $(TARGET)_asan $(SRCS)
	./$(TARGET)_asan

# Memory check with valgrind (Linux only). -g keeps line numbers in reports.
valgrind:
	$(CXX) $(CXXFLAGS) -g -o $(TARGET)_vg $(SRCS)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)_vg

# Remove generated files
clean:
	rm -f $(OBJS) $(TARGET) $(TARGET)_asan $(TARGET)_vg

# Print the usage list
help:
	@echo "make          build ./$(TARGET)"
	@echo "make run      build and run"
	@echo "make asan     memory check (AddressSanitizer)"
	@echo "make valgrind memory check (valgrind)"
	@echo "make clean    delete generated files"

# These names are commands, not files
.PHONY: all run asan valgrind clean help
