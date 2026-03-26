#include <vector>
#include <string>

double my_div(int k, double m);
double my_div(double m, int k);
double my_div(int m, int k);
double my_div(double a, double b);

template <typename T>
T my_abs(T x){
	if (x > 0)
		return x;
	return -x;
}

template <typename T>
T my_prod(std::vector<T> x){
	int n = x.size();
	T prod = x[0];
	for (int i = 1; i < n; i++){
		prod *= x[i];
	};
	return prod;
};

class Array{
public:
	std::vector<double> data;
	int n_dim;
	std::vector<int> dimensions;

	// possible constructors:
	Array();
	Array(int);
	Array(int, int);
	Array(int, int, int);
	Array(int, std::vector<double>);
	Array(int, int, std::vector<double>);
	Array(int, int, int, std::vector<double>);
	Array(std::string filename);

	// general number of dimensions
	Array(std::vector<int>);
	Array(std::vector<int>, std::vector<double>);

	// getters
	double get_value(int);
	double get_value(int, int);
	double get_value(int, int, int);
	double get_value_rolling(int);
	double get_value_rolling(int, int);
	double get_value_rolling(int, int, int);
	double get_value(std::vector<int>);

	int get_size();

	// filling in with data goes here
	void insert_value(int, double);
	void insert_value(int, int, double);
	void insert_value(int, int, int, double);
	void insert_value(std::vector<int>, double);

	void insert_value_rolling(int, double);
	void insert_value_rolling(int, int, double);
	void insert_value_rolling(int, int, int, double);
	
	void insert_value(int, std::vector<double>);
	void insert_array(int, int, Array&);

	void reset();
	void normalize(); // sets values to [-1,1], maybe do find a better name, maybe allow for more elasticity

	double compute_mean_line(int);
	double mean();
	double sd();

	// across time because first axis is priviliged, I don't need any sort of general indexing, if I will, will change it
	Array compute_norm_across_time(); 

	// debugging and output
	void dump_to_textfile(std::string, bool);
	void print_first_values(int);

	// operators
	Array& operator*=(const double& mult){
		for (int i = 0; i < data.size(); i++)
			data[i] *= mult;
		return *this;
	}

	// TODO add matrix multiplication
};

