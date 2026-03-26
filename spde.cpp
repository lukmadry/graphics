#include "spde.h"
// solution without interaction
using namespace std;

// mozna napisac test do tego
void compute_laplacian_on_torus(Array &soln_arr, Array &target_laplacian_arr, double dx, int time_idx){
	int Ng = target_laplacian_arr.dimensions[0];
	double valx, valy;
	for (int i = 0; i < Ng; i++){
		for (int j = 0; j < Ng; j++){
			valx = (-2)*soln_arr.get_value_rolling(time_idx, i, j) + soln_arr.get_value_rolling(time_idx, i-1, j) + soln_arr.get_value_rolling(time_idx, i+1, j);
			valy = (-2)*soln_arr.get_value_rolling(time_idx, i, j) + soln_arr.get_value_rolling(time_idx, i, j-1) + soln_arr.get_value_rolling(time_idx, i, j+1);
			valx /= dx*dx;
			valy /= dx*dx;
			target_laplacian_arr.insert_value(i, j, valx + valy);
		};
	};
};

// void compute_laplacian_on_box(Array &soln_arr, Array &target_laplacian_arr, double dx, int time_idx){
// 	int Ng = target_laplacian_arr.dimensions[0];
// 	double valx, valy;
// 	for (int i = 1; i < Ng-1; i++){
// 		for (int j = 1; j < Ng-1; j++){
// 			valx = (-2)*soln_arr.get_value(time_idx, i, j) + soln_arr.get_value(time_idx, i-1,j) + soln_arr.get_value(time_idx, i+1, j);
// 			valy = (-2)*soln_arr.get_value(time_idx, i, j) + soln_arr.get_value(time_idx, i, j-1) + soln_arr.get_value(time_idx, i, j+1);
// 			valx /= dx*dx;
// 			valy /= dy*dy;
// 			target_laplacian_arr.insert_value(i, j, valx + valy);
// 		};
// 	};
// };

// prepare for generalized Laplacian
// L[g] = \sum_{i=1}^d \sum_{j=1}^d \partial_{x_i,x_j} [A^{ij} V], wiec trzeba bedzie przepisac
// dodaj wskazniki do obiektow funkcji w argumentach, chyba powinno byc lzej w ten sposob (chociaz mozna sprobowac sprofilowac dwie wersje)
// void compute_laplacian_on_box_with_functions(Array &soln_arr, Array &target_laplacian_arr, std::function<double(double)> fn, double dx, int time_idx){
// 	int Ng = target_laplacian_arr.dimensions[0];
// 	double valx, valy;
// 	for (int i = 1; i < Ng-1; i++){
// 		for (int j = 1; j < Ng-1; j++){
// 			valx = (-2)*soln_arr.get_value(time_idx, i, j) + soln_arr.get_value(time_idx, i-1,j) + soln_arr.get_value(time_idx, i+1, j);
// 			valy = (-2)*soln_arr.get_value(time_idx, i, j) + soln_arr.get_value(time_idx, i, j-1) + soln_arr.get_value(time_idx, i, j+1);
// 			valx /= dx*dx;
// 			valy /= dy*dy;
// 			target_laplacian_arr.insert_value(i, j, valx + valy);
// 		};
// 	};
// };

Array generate_solution_array(Array init_fn, Array noise_array, double dt, double dx, double T = 1){
	int N_steps = (int) my_div(T, dt);
	int N_grid = (int) my_div(1, dx);
	Array soln_arr(N_steps, N_grid, N_grid);
	Array laplacian_arr(N_grid, N_grid);
	soln_arr.insert_array(0, 0, init_fn);
	// here goes an assert that init_fn has to be equal in size to (N_grid, N_grid)
	// then we put soln_arr(1, :, :) to be the same thing as init_fn

	for (int i = 1; i < N_steps; i++){
		compute_laplacian_on_torus(soln_arr, laplacian_arr, dx, i-1);
		for (int k = 0; k < N_grid; k++){
			for (int l = 0; l < N_grid; l++){
				soln_arr.insert_value(i, k, l, soln_arr.get_value(i-1, k, l) + dt * laplacian_arr.get_value(k, l));
			};
		};
		laplacian_arr.reset();
	};
	return soln_arr;
};

Array generate_init_condition_periodic(int N_grid, double dx){
	Array init_cond(N_grid, N_grid);
	for (int i = 0; i < N_grid; i++){
		for (int j = 0; j < N_grid; j++){
			init_cond.insert_value(i, j, sin(6.28*i*dx) + cos(6.28*j*dx));
		};
	};
	return init_cond;
};

Array generate_gaussian_init_cond(int N_grid, int cx, int cy, double dx){
	Array init_cond(N_grid, N_grid);
	for (int i = 0; i < N_grid; i++){
		for (int j = 0; j < N_grid; j++){
			init_cond.insert_value(i, j, exp(-pow( (i - cx)%N_grid * dx, 2) - pow( (j - cy)%N_grid * dx, 2)));
		};
	};
	return init_cond;
};

// solution with interaction