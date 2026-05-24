CXX := c++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic

.PHONY: all experiment plots clean

all: string_sort_lab

string_sort_lab: solutions/A1/A1_experiment.cpp solutions/A1/StringAlgorithms.hpp
	$(CXX) $(CXXFLAGS) solutions/A1/A1_experiment.cpp -o string_sort_lab

experiment: string_sort_lab
	./string_sort_lab

plots:
	python3 solutions/A1/plot_results.py

clean:
	rm -f string_sort_lab
	rm -f solutions/A1/results.csv solutions/A1/quick_results.csv
	rm -f solutions/A1/graphs/*.png solutions/A1/graphs/*.svg
