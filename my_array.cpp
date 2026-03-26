#include <vector>
#include <iostream>
#include <fstream>
#include <math.h>

#ifndef MY_ARRAY_H
#include "my_array.h"
#define MY_ARRAY_H
#endif

double my_div(int k, double m){
	return (double) k / m;
};

double my_div(double m, int k){
	return m / (double) k;
};

double my_div(int m, int k){
	return (double) m / (double) k;
};

double my_div(double a, double b){
	return a/b;
};

// here we are going to store matrices. We intend to keep them as 1d objects that will pretend to be 2D or 3D


Array::Array(){
	n_dim = 0;
	this->dimensions = std::vector<int>();
	this->data = std::vector<double>();
}

Array::Array(int size){
	n_dim = 1;

	this->dimensions.push_back(size);
	for (int i = 0; i < size; i++){
		this->data.push_back(0);
	};
};

Array::Array(int sizex, int sizey){
	this->n_dim = 2;
	this->dimensions.push_back(sizex);
	this->dimensions.push_back(sizey);
	for (int i = 0; i < sizex * sizey; i++)
		this->data.push_back(0);
};

Array::Array(int sizex, int sizey, int sizez){
	this->n_dim = 3;

	this->dimensions = {sizex, sizey, sizez};
	std::cout << this->dimensions[0] << ", " << this->dimensions[1] << ", " << this->dimensions[2] << std::endl;
	for (int i = 0; i < sizex*sizey*sizez; i++){
		this->data.push_back(0);
	};
};

Array::Array(std::vector<int> dim_vec){
	if (dim_vec.size() == 1){
		this->dimensions.push_back(dim_vec[0]);
	} else if (dim_vec.size() == 2){
		this->dimensions.push_back(dim_vec[0]);
		this->dimensions.push_back(dim_vec[1]);
	} else if (dim_vec.size() == 3){
		this->dimensions.push_back(dim_vec[0]);
		this->dimensions.push_back(dim_vec[1]);
		this->dimensions.push_back(dim_vec[2]);
	} else {
		throw std::invalid_argument("dimension vector too large, currently we accept only up to three dimensions");
	};
};

Array::Array(std::string filename){

};

double Array::compute_mean_line(int i){
	double mean = 0;
	for (int j = 0; j < this->dimensions[1]; j++){
		mean += this->get_value(i, j);
	};
	mean /= this->dimensions[1];
	return mean;
};

double Array::mean(){
	double mean = 0;
	for (int i = 0; i < this->data.size(); i++){
		mean += this->data[i];
	};
	return mean / data.size();
};

double Array::sd(){
	double mean, sd = 0;
	mean = this->mean();
	for (int i = 0; i < this->data.size(); i++){
		sd += pow(this->data[i] - mean, 2);
	};
	return sd / this->data.size();
};

double Array::get_value(int i){
	assert(i >= 0 && i < this->dimensions[0]);
	return this->data[i];
};

double Array::get_value(int line, int column){
	// TODO add assert
	return this->data[ this->dimensions[1] * line + column ];
};

double Array::get_value(int line, int column, int depth){
	// TODO add assert
	return this->data[this->dimensions[1]*this->dimensions[2]*line + this->dimensions[2]*column + depth];
};

double Array::get_value_rolling(int i){
	assert(i > -this->dimensions[0]);
	if (i < 0)
		i += this->dimensions[0];
	return this->data[i % this->dimensions[0]];
};

double Array::get_value_rolling(int i, int j){
	assert(i > -this->dimensions[0] and j > -this->dimensions[1]);
	if (i < 0)
		i += this->dimensions[0];
	if (j < 0)
		j += this->dimensions[1];
	i = i % this->dimensions[0];
	j = j % this->dimensions[1];
	return this->get_value(i, j);
};

double Array::get_value_rolling(int i, int j, int k){
	assert(i > -this->dimensions[0] and j > -this->dimensions[1] and k > -this->dimensions[2]);
	if (i < 0)
		i += this->dimensions[0];
	if (j < 0)
		j += this->dimensions[1];
	if (k < 0)
		k += this->dimensions[2];

	i = i % this->dimensions[0];
	j = j % this->dimensions[1];
	k = k % this->dimensions[2];

	return this->get_value(i, j, k);
};

void Array::insert_value(int i, double val){
	assert(i >= 0 && i < this->dimensions[0] && this->n_dim == 1);
	this->data[i] = val;
};

void Array::insert_value(int i, int j, double val){
	assert(this->n_dim == 2);
	this->data[ this->dimensions[1] * i + j ] = val;
};

void Array::insert_value(int line, int column, int depth, double val){
	assert(this->n_dim == 3);
	this->data[this->dimensions[1]*this->dimensions[2]*line + this->dimensions[2]*column + depth] = val;
};

void Array::insert_value(std::vector<int> idx, double val){
	assert(this->n_dim == 3);
	this->data[this->dimensions[1]*this->dimensions[2]*idx[0] + this->dimensions[2]*idx[1] + idx[2]] = val;
}

void Array::insert_value(int line, std::vector<double> values){
	assert(this->n_dim == 2 and values.size() == this->dimensions[1]);

	for (int j = 0; j < this->dimensions[1]; j++){
		this->data[ this->dimensions[1] * line + j ] = values[j];
	};
};

void Array::insert_array(int dim, int index, Array &input_array){
	assert(this->n_dim == 3); // in principle this should work for bigger dims as well but I would have needed to use some interator for n-ary loop
	assert(input_array.n_dim == 2);
	assert(index >= 0 and index < this->dimensions[dim]);

	// there must be some boilerplate code on vectors that will compare it for me
	std::vector<int> dims_to_change;
	// int already_jumped = 0;
	for (int n = 0; n < this->n_dim; n++){
		if (n != dim)
			dims_to_change.push_back(n);
	};

	std::vector<int> idx = {0, 0, 0};
	idx[dim] = index;
	for (int i = 0; i < this->dimensions[dims_to_change[0]]; i++){
		for (int j = 0; j < this->dimensions[dims_to_change[1]]; j++){
			idx[dims_to_change[0]] = i;
			idx[dims_to_change[1]] = j;
			this->insert_value(idx, input_array.get_value(i, j));
		};
	};

	std::cout << "reached the end of insert array " << std::endl;
};

void Array::dump_to_textfile(std::string filename, bool append){

	std::ofstream im_file;

	if (append)
		im_file.open(filename, std::ios_base::app);
	else
		im_file.open(filename);

	if (this->n_dim == 1){
		for (int i = 0; i < this->data.size(); i++){
			im_file << this->data[i] << " ";
		};
	};
	if (this->n_dim == 2) {
		for (int i = 0; i < this->dimensions[0]; i++){
			for (int j = 0; j < this->dimensions[1]; j++){
				im_file << this->data[ i * this->dimensions[1] + j ] << " ";
			};
			im_file << std::endl;
		};
	};
	im_file << std::endl;
	im_file.close();
};

void Array::reset(){
	for (int i = 0; i < this->data.size(); i++)
		this->data[i] = 0;
};

double mean_tot(Array a){
	int tot = a.data.size();
	double m(0);
	for (int i = 0; i < tot; i++){
		m += a.data[i];
	};
	return my_div(m, tot);
};

double mean_tot(std::vector<double> a){
	double m(0);
	int tot = a.size();
	for (int i = 0; i < tot; i ++){
		m += a[i];
	};
	return my_div(m, tot);
};

template <typename T>
T my_min(T x, T y){
	if (x<y)
		return x;
	return y;
};

void Array::print_first_values(int number){
	if (this->n_dim != 2){
		for (int i = 0; i < my_min<int>(number, this->data.size()); i++){
			std::cout << this->data[i] << " ";
		};
	};
	if (this->n_dim == 2) {
		for (int i = 0; i < my_min<int>(number, this->dimensions[0]); i++){
			for (int j = 0; j < this->dimensions[1]; j++){
				std::cout << this->data[ i * this->dimensions[1] + j ] << " ";
			};
			std::cout << std::endl;
		};
	};
};

Array Array::compute_norm_across_time(){
	Array norm_array(this->dimensions[0]);
	double curr_norm(0);
	if (this->n_dim == 2){
		for (int i = 0; i < this->dimensions[0]; i++){
			for (int j = 0; j < this->dimensions[1]; j++){
				curr_norm += pow(this->get_value(i, j), 2);
			};
			norm_array.insert_value(i, pow(curr_norm, 0.5));
			curr_norm = 0;
		};
	}

	if (this->n_dim == 3){
		for (int i = 0; i < this->dimensions[0]; i++){
			for (int j = 0; j < this->dimensions[1]; j++){
				for (int z = 0; z < this->dimensions[2]; z++){
					curr_norm += pow(this->get_value(i, j, z), 2);
				};
			};
			norm_array.insert_value(i, pow(curr_norm, 0.5));
			curr_norm = 0;
		};
	};
	return norm_array;
};

int Array::get_size(){
	return my_prod(this->dimensions);
}

void Array::normalize(){
	double maxval, minval, dif;
	int size;
	size = this->get_size();
	maxval = this->data[0];
	minval = this->data[0];
	for (int i = 0; i < size; i++){
		maxval = std::max(maxval, this->data[i]);
		minval = std::min(minval, this->data[i]);
	};

	dif = maxval - minval;

	for (int i = 0; i < size; i++){
		this->data[i] = (this->data[i] - minval) / (dif);
	};
};