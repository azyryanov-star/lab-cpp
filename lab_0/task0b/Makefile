CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = wordcount
OBJECTS = main.o word_count_app.o word_stat.o word_entry.o csv_writer.o text_reader.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJECTS)

main.o: main.cpp word_count_app.h word_stat.h word_entry.h
word_count_app.o: word_count_app.cpp word_count_app.h word_stat.h word_entry.h csv_writer.h
word_stat.o: word_stat.cpp word_stat.h word_entry.h text_reader.h
word_entry.o: word_entry.cpp word_entry.h
csv_writer.o: csv_writer.cpp csv_writer.h word_entry.h word_stat.h
text_reader.o: text_reader.cpp text_reader.h

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET) tests/sample1.txt out1.csv
	./$(TARGET) tests/sample2.txt out2.csv
	./$(TARGET) tests/sample3.txt out3.csv

clean:
	rm -f $(TARGET) main.exe *.o

.PHONY: all run clean
