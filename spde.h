#include <cmath>

#ifndef MY_ARRAY_H
#include "my_array.h"
#define MY_ARRAY_H
#endif

void compute_laplacian_on_torus(Array &, Array &, double, int);

Array generate_solution_array(Array, Array, double, double, double);
Array compute_solution_norm(Array);


Array generate_init_condition_periodic(int, double);

Array generate_gaussian_init_cond(int, int, int, double);
