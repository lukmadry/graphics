#include <iostream>
// #include <random>
#include <cstdlib>
#include <utility>
#include <cmath>
#include <fstream>
#include <array>
#include <stdlib.h>
#include <vector>
#include <SDL2/SDL.h>


#ifndef MY_ARRAY_H
#include "my_array.h"
#define MY_ARRAY_H
#endif

//Screen dimension constants

extern int SCREEN_WIDTH;
extern int SCREEN_HEIGHT;
extern int RADIUS;
extern int CANVAS_DEPTH;

extern double DEPTH_RENDERING_LIMIT;



struct FrameCoords{
	double left;
	double right;
	double up;
	double bottom;
};

struct CanvasPoint{
	double x, y;
};

struct SpacePoint{
	double x, y, z;
};

void print_sp(SpacePoint sp);

double norm(double cx, double cy, bool root);

double norm_three(double cx, double cy, double cz, bool root);

double norm(SpacePoint &sp);

double norm(CanvasPoint &cp);

double norm_diff_cp(CanvasPoint &cpone, CanvasPoint &cptwo);

double norm_diff_sp(SpacePoint spone, SpacePoint sptwo);

void draw_circle_around_the_point(SDL_Renderer* rend, double cx, double cy, int RADIUS, int col);

double rescale(double x, double old_left, double old_right, double new_left, double new_right);
	
void fill_vector(std::vector<double> &vec, double scalar);

void draw_a_line(SDL_Renderer *rend, std::vector<double> &line_cont);

class Line3D{
public:
	
	Line3D(double, double, double, double, double, double);
	
	double start_x, start_y, start_z, end_x, end_y, end_z, length;
	void rotate_angle_x(double);
	void rotate_angle_y(double);
	void rotate_angle_z(double);
	void rotate(double, double, double);
	
	void fill_projection_line(int, std::vector<double>&, FrameCoords, FrameCoords);
};


class Rectangle{
public:

	SpacePoint sp;
	double width, height, step;
	int n_steps_width, n_steps_height;

	SpacePoint width_vector, height_vector;
	SpacePoint width_vector_normalized, height_vector_normalized;

	// to be filled in when needed
	std::array<double, 9> rotation_matrix;
	std::array<int, 3> colors;

	Rectangle();
	Rectangle(SpacePoint, double, double, FrameCoords*, FrameCoords*, double);
	Rectangle(SpacePoint, SpacePoint, SpacePoint, FrameCoords*, FrameCoords*, double);

	void fill_rotation_matrix(double, int);
	void rotate_inplace(double, int);
	void rotate_around(double, SpacePoint, int);
	void fill_on_canvas(SDL_Renderer*);
	void set_colors(int, int, int);
	void fill_on_canvas_with_depth_map(SDL_Renderer*, std::vector<double>*);

	void print_debug();

	FrameCoords* canvas;
	FrameCoords* screen;
};


class Triangle{
public:
	std::array<double, 9> vertices;
	std::vector<CanvasPoint> canvas_vertices;
	std::array<int, 3> colors;
	double length_first_third, length_first_second, length_second_third;
	
	// Triangle(double, double, double,double, double, 
	// double,double, double, double, FrameCoords* canvas, FrameCoords* screen);
	Triangle();
	Triangle(std::array<double, 9>, FrameCoords*, FrameCoords*);
	Triangle(SpacePoint spone, SpacePoint sptwo, SpacePoint spthree, FrameCoords*, FrameCoords*);
	
	FrameCoords* canvas;
	FrameCoords* screen;
	
	void fill_on_canvas(SDL_Renderer*);
	void fill_on_canvas_moving_line(SDL_Renderer*, std::vector<double>*, double step = 0.5, bool verbose = 0);
	void fill_on_canvas_one_side(SDL_Renderer*, std::vector<double>*, int, int, int);

	void move_vertice(int i, double dx, double dy, double dz);
	void project_vertex(int i);

	void move(SpacePoint sp);

	void set_colors(int, int, int);

	void rotate(double, SpacePoint, int);
	void rotate_with_matrix(std::array<double, 9>&, SpacePoint);
	void rotate_around_vertex_with_matrix(int, std::array<double, 9> &matrix);
	void rotate_around_vertex_with_angle(double, int, int);

	SpacePoint get_vertex_as_sp(int);

	void print_vertices();
	void print_canvas_vertices();
	void print_lengths();
	void print_canvas_lengths();

};

class Disc{
public:
	SpacePoint center, hyperplane_vecone, hyperplane_vectwo;
	int triangles_nr;
	double angle, layers_distance, radius;

	Disc(int, double, SpacePoint, FrameCoords*, FrameCoords*);

	std::vector<Triangle> triangles;
	std::vector<Rectangle> rectangles;

	std::array<double, 9> rotation_matrix;
	std::array<double, 9> change_of_basis_matrix;

	void fill_on_canvas(SDL_Renderer* gRenderer, std::vector<double>*, bool);
	void fill_on_canvas_border(SDL_Renderer* gRenderer, std::vector<double>*, bool);

	void rotate(double, SpacePoint, int);
	void move(SpacePoint);

	void print_triangles();
	void print_triangles_on_canvas();
};

class Torus{
public:
	SpacePoint center;
	double bigradius, smallradius, inter_disc_angle;
	int n_discs, n_triangles, n_triagnles_to_paint;
	std::array<double, 3> angles;
	std::array<int, 3> colors_edges;
	std::array<int, 6> colors_fill;

	std::vector<Disc> discs;
	std::vector<Triangle> triangles_to_paint;

	FrameCoords* torus_canvas_ptr;
	FrameCoords* torus_screen_ptr;
	std::vector<double>* depth_map_ptr;

	Array* values;

	Torus();
	Torus(SpacePoint, double, double, int, int, double, double, double, FrameCoords*, FrameCoords*);

	void fill_on_canvas_skeleton(SDL_Renderer*, std::vector<double>*, int);
	void fill_on_canvas_full(SDL_Renderer*, std::vector<double>*, double);
	void fill_on_canvas_full_partial(SDL_Renderer*, std::vector<double>*, int, double);
	void rotate(double, int);

	void insert_value_array_static(Array*);
	void insert_value_array_time(Array*);

	void paint_with_array_static(Array*);
	void paint_with_array_time_idx(int);
	void paint_with_array_external(Array*);

	void set_color_edges(int, int, int);
	void set_colors_to_fill(int, int, int, int, int, int);
	void set_colors_with_array_static();
	void set_colors_with_array_time_idx(int, bool);
};


class Box{
public:
	SpacePoint sp;
	double height, width, length;
	SpacePoint height_vector, width_vector, length_vector;
	SpacePoint height_vector_normalized, width_vector_normalized, length_vector_normalized;

	Box();
	Box(SpacePoint, double, double, double, FrameCoords*, FrameCoords*, std::vector<double>*);

	std::array<Rectangle, 6> rectangles;

	void rotate_inplace(double, int);
	void rotate_around(double, SpacePoint, int);
	void move(SpacePoint);
	void fill_on_canvas(SDL_Renderer*);
	void print_debug();

	FrameCoords* canvas;
	FrameCoords* screen;

	std::vector<double>* depth_map_ptr;
};