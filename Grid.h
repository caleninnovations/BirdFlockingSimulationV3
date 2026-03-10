#pragma once
#include <vector>
#include <cassert>

template<typename T>
struct Grid {
	int rows;
	int cols;
	std::vector<T> data;

	Grid(int r, int c) {
		rows = r;
		cols = c;
		data.resize(r * c);
	}

	T& at(int i, int j) {
		assert(i >= 0 && i < rows);
		assert(j >= 0 && j < cols);
		return data[i * cols + j];
	}
	
};