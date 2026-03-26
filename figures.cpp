
using namespace std;

#ifndef FIGURES_H
#include "figures.h"
#define FIGURES_H
#endif

int SCREEN_WIDTH = 960;
int SCREEN_HEIGHT = 640;
int RADIUS = 300;
int CANVAS_DEPTH = 150;

double DEPTH_RENDERING_LIMIT = 5000;


void print_sp(SpacePoint sp){
	cout << "x: " << sp.x << ", y:" << sp.y << ", z:" << sp.z << endl;
};

double norm(double cx, double cy, bool root=1){
    if (root)
        return pow( pow(cx, 2) + pow(cy, 2), 0.5);
    return pow(cx, 2) + pow(cy, 2);
};

double norm_three(double cx, double cy, double cz, bool root = 1){
	double d = pow(cx, 2) + pow(cy, 2) + pow(cz, 2);
	if (root)
		return pow(d, 0.5);
	return d;
};

double norm(SpacePoint &sp){
	double s(0);
	s += pow(sp.x, 2) + pow(sp.y, 2) + pow(sp.z, 2);
	return pow(s, 0.5);
};

double norm(CanvasPoint &cp){
	double s(0);
	s += pow(cp.x, 2) + pow(cp.y, 2);
	return pow(s, 0.5);
};

double norm_diff_cp(CanvasPoint &cpone, CanvasPoint &cptwo){
	double s(0);
	s += pow(cpone.x - cptwo.x, 2) + pow(cptwo.y - cpone.y, 2);
	return pow(s, 0.5);
}

double norm_diff_sp(SpacePoint spone, SpacePoint sptwo){
	return norm_three(spone.x - sptwo.x, spone.y - sptwo.y, spone.z - sptwo.z);
};

void draw_circle_around_the_point(SDL_Renderer* rend, double cx, double cy, int RADIUS, int col=255){
    SDL_SetRenderDrawColor(rend, col, col, col, col);
    for (int i = - RADIUS; i < RADIUS; i++){
        for (int j = - RADIUS; j < RADIUS; j++){
            double dist = norm(i, j);
            if (dist < RADIUS)
                SDL_RenderDrawPoint(rend, cx + i, cy + j);
        };
    };
};

double rescale(double x, double old_left, double old_right, double new_left, double new_right){
	return (x - old_left)/(old_right - old_left) * (new_right - new_left) + new_left;
};
	
// so far we assume that the observer will be always at zero.
CanvasPoint project_to_observer(SpacePoint pt){
	CanvasPoint cp;
	cp.x = (double) CANVAS_DEPTH / pt.z * pt.x;
	cp.y = (double) CANVAS_DEPTH / pt.z * pt.y;
	return cp;
};

CanvasPoint position_normalized(double px, double py, double pz){
	CanvasPoint cp;
	cp.x = (double) CANVAS_DEPTH / pz * px;
	cp.y = (double) CANVAS_DEPTH / pz * py;
	return cp;
};

SpacePoint multiply(SpacePoint old_sp, double mult){
	SpacePoint sp;
	sp.x = mult * old_sp.x;
	sp.y = mult * old_sp.y;
	sp.z = mult * old_sp.z;
	return sp;
};

void add_sp(SpacePoint &old_sp, SpacePoint new_sp){
	old_sp.x += new_sp.x;
	old_sp.y += new_sp.y;
	old_sp.z += new_sp.z;
};


Line3D::Line3D(double sx, double sy, double sz, double ex, double ey, double ez){
	start_x = sx;
	start_y = sy;
	start_z = sz;
	end_x = ex;
	end_y = ey;
	end_z = ez;
	length = norm_three(ex - sx, ey - sy, ez - sz);
}; 

void Line3D::fill_projection_line(int n, std::vector<double>& line_vect,
		FrameCoords canvas, FrameCoords screen){
	double shift_x(0), shift_y(0), shift_z(0);
	shift_x = (end_x - start_x)/n;
	shift_y = (end_y - start_y)/n;
	shift_z = (end_z - start_z)/n;
	double currx, curry, currz;
	CanvasPoint cp;
	currx = start_x;
	curry = start_y;
	currz = start_z;
	
	for (int i = 0; i < n; i++){
		cp = position_normalized(currx, curry, currz);
		cp.x = (cp.x - canvas.left) / (canvas.right - canvas.left) * (screen.right - screen.left) + screen.left;
		cp.y = (cp.y - canvas.bottom) / (canvas.up - canvas.bottom) * (screen.up - screen.bottom) + screen.bottom;
		line_vect.push_back(cp.x);
		line_vect.push_back(cp.y);
		currx += shift_x;
		curry += shift_y;
		currz += shift_z;
	};
};

void draw_a_line(SDL_Renderer* rend, std::vector<double> &line_cont){
    int length = line_cont.size() / 2;
    for (int i = 0; i < length; i++){
        SDL_RenderDrawPoint(rend, (int) line_cont[2*i], (int) line_cont[2*i+1]);
    };
};

void print_twodim_line(std::vector<double> &line_vect, int first_steps=5){
	for (int i = 0; i < first_steps; i++){
		cout << line_vect[2*i] << ", " << line_vect[2*i+1] << endl;
	};
	cout << endl;
};

void rotate_vertices(std::array<double, 9>& matrix, std::array<double, 9>& vertices, int pos){
	std::array<double, 3> temp;
	for (int i = 0; i < 3; i++){
		for (int j = 0; j < 3; j++){
			temp[i] += matrix[3*i + j] * vertices[pos+j];
		};
	};
};

void apply_matrix_to_vertices(std::array<double, 9>& vertices, std::array<double, 9>& matrix){
	double tempone, temptwo;

	for (int i = 0; i < 3; i++){
		tempone = matrix[0] * vertices[3*i] + matrix[1] * vertices[3*i+1] + matrix[2] * vertices[3*i+2];
		temptwo = matrix[3] * vertices[3*i] + matrix[4] * vertices[3*i+1] + matrix[5] * vertices[3*i+2];
		vertices[3*i + 2] = matrix[6] * vertices[3*i] + matrix[7] * vertices[3*i+1] + matrix[8] * vertices[3*i+2];
		vertices[3*i] = tempone;
		vertices[3*i+1] = temptwo;
	};
};

void create_rotation_matrix_around_z(double angle, std::array<double, 9>& matrix){
	matrix = {cos(angle), -sin(angle), 0, sin(angle), cos(angle), 0, 0, 0, 1};
};

void create_rotation_matrix_around_y(double angle, std::array<double, 9>& matrix){
	matrix = {cos(angle), 0, sin(angle), 0, 1, 0, -sin(angle), 0, cos(angle)};
};

void create_rotation_matrix_around_x(double angle, std::array<double, 9>& matrix){
	matrix = {1, 0, 0, 0, cos(angle), -sin(angle), 0, sin(angle), cos(angle)};
};

void rotate_space_point(std::array<double, 9>& matrix, SpacePoint& sp){
	double tempx = matrix[0] * sp.x + matrix[1] * sp.y + matrix[2] * sp.z;
	double tempy = matrix[3] * sp.x + matrix[4] * sp.y + matrix[5] * sp.z;
	sp.z = matrix[6] * sp.x + matrix[7] * sp.y + matrix[8] * sp.z;
	sp.x = tempx;
	sp.y = tempy;
};

void print_matrix(std::array<double, 9> &matrix){
	for (int i = 0; i < 3; i++){
		for (int j = 0; j < 3; j++){
			cout << matrix[3*i +j] << ", "; 
		};
		cout << endl;
	};
};

double scalar_product(std::array<double, 3> firvec, std::array<double, 3> secvec){
	double s(0);
	for (int i = 0; i < 3; i++){
		s += firvec[i] * secvec[i];
	}

	return s;
};

double scalar_product(SpacePoint spone, SpacePoint sptwo){
	return spone.x * sptwo.x + sptwo.y * sptwo.y + spone.z * sptwo.z;
};

void normalize_vector(SpacePoint sp_orig, SpacePoint &sp_new){
	double norm = pow(sp_orig.x, 2) + pow(sp_orig.y, 2) + pow(sp_orig.z, 2);
	norm = pow(norm, 0.5);

	sp_new.x = sp_orig.x/norm;
	sp_new.y = sp_orig.y/norm;
	sp_new.z = sp_orig.z/norm;
};

void normalize_vector_inplace(SpacePoint &sp_orig){
	double norm = pow(sp_orig.x, 2) + pow(sp_orig.y, 2) + pow(sp_orig.z, 2);
	norm = pow(norm, 0.5);

	sp_orig.x = sp_orig.x/norm;
	sp_orig.y = sp_orig.y/norm;
	sp_orig.z = sp_orig.z/norm;
};

// TODO canvas is passed because you will need to implement rescaling
double get_value_from_depth_map(std::vector<double> *depth_map_ptr, FrameCoords* screen_ptr, double x, double y, bool verbose = 0){
	// x, y are going to be values on canvas, so you need to convert them to indices in depth map
	// cout << "inside depth map " << x << ", " << y << endl;
	int i = (int) (x - screen_ptr->left);
	int j = (int) (y - screen_ptr->bottom);

	// cout << "i, j" << i << ", " << j << endl;
	// cout << "depth map size " << (*depth_map_ptr).size() << endl;
	// cout << "idx: " << j * SCREEN_WIDTH + i << endl;
	// cout << "depth map size " << SCREEN_WIDTH * SCREEN_HEIGHT << endl;
	if (i > 0 and i < screen_ptr->right and j > 0 and j < screen_ptr->up)
		return (*depth_map_ptr)[j * SCREEN_WIDTH + i];
	return DEPTH_RENDERING_LIMIT;
};

void insert_value_to_depth_map(std::vector<double> *depth_map_ptr, FrameCoords* screen_ptr, double x, double y, double value, bool verbose = 0){
	int i = (int) (x - screen_ptr->left);
	int j = (int) (y - screen_ptr->bottom);
	// if (verbose){
	// 	cout << "coordinates passed to depth map: " << x << ", " <<y << endl;
	// 	cout << "coordinates computed as coordinates of a depth map: " << i << ", " << j << endl;
	// }
	// cout << "inserting stuff to DM" << endl;
	if (i > 0 and i < screen_ptr->right and j > 0 and j < screen_ptr->up)
		(*depth_map_ptr)[j * SCREEN_WIDTH + i] = value;
};


void paint_line_between_points(SpacePoint point_one, SpacePoint point_two, int n_steps, SDL_Renderer *grend,
	std::vector<double>* depth_map_ptr, FrameCoords* canvas_ptr, FrameCoords* screen_ptr){
	double shift_x, shift_y, shift_z;

	shift_x = (point_two.x - point_one.x)/n_steps;
	shift_y = (point_two.y - point_one.y)/n_steps;
	shift_z = (point_two.z - point_one.z)/n_steps;

	double currx, curry, currz, depth;
	CanvasPoint cp;
	currx = point_one.x;
	curry = point_one.y;
	currz = point_one.z;

	for (int i = 0; i < n_steps; i++){
		cp = position_normalized(currx, curry, currz);
		cp.x = rescale(cp.x, canvas_ptr->left, canvas_ptr->right, screen_ptr->left, screen_ptr->right);
		cp.y = rescale(cp.y, canvas_ptr->bottom, canvas_ptr->up, screen_ptr->bottom, screen_ptr->up);

		depth = get_value_from_depth_map(depth_map_ptr, screen_ptr, cp.x, cp.y);
		if (currz < depth){
			SDL_RenderDrawPoint(grend, cp.x, cp.y);
			insert_value_to_depth_map(depth_map_ptr, screen_ptr, cp.x, cp.y, currz);
		};

		currx += shift_x;
		curry += shift_y;
		currz += shift_z;
	};
};

Rectangle::Rectangle(){
	cout << "empty rectangle constructed!" << endl;
	sp = {0, 0, 0};
	width = 1;
	height = 1;

	width_vector = {0, width, 0};
	width_vector_normalized = {0, 1, 0};
	height_vector = {height, 0, 0};
	height_vector_normalized = {1, 0, 0};
};

void Rectangle::print_debug(){
	cout << "height vector" << height_vector.x << ", " << height_vector.y << ", " << height_vector.z << endl;
	cout << "width vector" << width_vector.x << ", " << width_vector.y << ", " << width_vector.z << endl;
	cout << "norms: height " << norm(height_vector) << ", width: " << norm(width_vector) << endl; 
	cout << "step: " << step << endl;
	cout << n_steps_width << ", " << n_steps_height << endl;
	cout << endl;
};

void Rectangle::set_colors(int r, int g, int b){
	colors[0] = r;
	colors[1] = g;
	colors[2] = b;
};

Rectangle::Rectangle(SpacePoint sp, double height, double width, FrameCoords* canvas_ptr, FrameCoords* screen_ptr, double step=0.5){
	this->sp = sp;
	this->step = step;

	width_vector = {0, width, 0};
	width_vector_normalized = {0, 1, 0};
	height_vector = {height, 0, 0};
	height_vector_normalized = {1, 0, 0};

	canvas = canvas_ptr;
	screen = screen_ptr;

	this->n_steps_width = (int) (width / step) + 1;
	this->n_steps_height = (int) (height / step) + 1;

	colors[0] = -1;
	colors[1] = -1;
	colors[2] = -1;
};

Rectangle::Rectangle(SpacePoint sp, SpacePoint height_vec, SpacePoint wid_vec, FrameCoords* canvas_ptr, FrameCoords* screen_ptr, double step=0.5){
	cout << "calling Rectangle" << endl;

	this->sp = sp;
	this->step = step;

	width_vector = wid_vec;
	width_vector_normalized = wid_vec;
	height_vector = height_vec;
	height_vector_normalized = height_vec;

	normalize_vector(width_vector, width_vector_normalized);
	normalize_vector(height_vector, height_vector_normalized);

	canvas = canvas_ptr;
	screen = screen_ptr;

	width = norm(width_vector);
	height = norm(height_vector);

	this->n_steps_width = (int) (width / step) + 1;
	this->n_steps_height = (int) (height / step) + 1;
};

void Rectangle::fill_rotation_matrix(double angle, int axis){
	if (axis == 0){
		create_rotation_matrix_around_x(angle, this->rotation_matrix);
	} else if(axis == 1){
		create_rotation_matrix_around_y(angle, this->rotation_matrix);
	} else if(axis == 2){
		create_rotation_matrix_around_z(angle, this->rotation_matrix);
	}
};

void Rectangle::rotate_inplace(double angle, int axis){
	fill_rotation_matrix(angle, axis);

	rotate_space_point(this->rotation_matrix, width_vector);
	normalize_vector(width_vector, width_vector_normalized);
	rotate_space_point(this->rotation_matrix, height_vector);
	normalize_vector(height_vector, height_vector_normalized);
};

void Rectangle::rotate_around(double angle, SpacePoint anchor_pt, int axis){
	SpacePoint distance;
	distance.x = sp.x - anchor_pt.x;
	distance.y = sp.y - anchor_pt.y;
	distance.z = sp.z - anchor_pt.z;

	fill_rotation_matrix(angle, axis);

	rotate_space_point(this->rotation_matrix, distance);
	rotate_space_point(this->rotation_matrix, width_vector);
	normalize_vector(width_vector, width_vector_normalized);
	rotate_space_point(this->rotation_matrix, height_vector);
	normalize_vector(height_vector, height_vector_normalized);

	sp.x = anchor_pt.x + distance.x;
	sp.y = anchor_pt.y + distance.y;
	sp.z = anchor_pt.z + distance.z;
};

void push_space_point(SpacePoint &sp_base, SpacePoint push){
	sp_base.x += push.x;
	sp_base.y += push.y;
	sp_base.z += push.z;
};

void push_space_point_by_scalar(SpacePoint &sp_base, SpacePoint &push, double scalar){
	sp_base.x += scalar*push.x;
	sp_base.y += scalar*push.y;
	sp_base.z += scalar*push.z;
};

SpacePoint add_space_points(SpacePoint spone, SpacePoint sptwo){
	SpacePoint sp;
	sp.x = spone.x + sptwo.x;
	sp.y = spone.y + sptwo.y;
	sp.z = spone.z + sptwo.z;
	return sp;
};


Triangle::Triangle(std::array<double, 9> vert, FrameCoords* canvas_ptr, FrameCoords* screen_ptr){
	vertices = vert;
	canvas = canvas_ptr;
	screen = screen_ptr;
	
	for (int i = 0; i < 3; i++){
		CanvasPoint cp = position_normalized(vertices[3*i], vertices[3*i+1], vertices[3*i+2]);
		cp.x = rescale(cp.x, canvas->left, canvas->right, screen->left, screen->right);
		cp.y = rescale(cp.y, canvas->bottom, canvas->up, screen->bottom, screen->up);
		canvas_vertices.push_back(cp);
	};

	length_first_third = norm_three(vertices[6] - vertices[0], vertices[7] - vertices[1], vertices[8] - vertices[2]);
	length_first_second = norm_three(vertices[3] - vertices[0], vertices[4] - vertices[1], vertices[5] - vertices[2]);
	length_second_third = norm_three(vertices[6] - vertices[3], vertices[7] - vertices[4], vertices[8] - vertices[5]);
};

Triangle::Triangle(SpacePoint spone, SpacePoint sptwo, SpacePoint spthree, FrameCoords* canvas_ptr, FrameCoords* screen_ptr){
	vertices[0] = spone.x;
	vertices[1] = spone.y;
	vertices[2] = spone.z;

	vertices[3] = sptwo.x;
	vertices[4] = sptwo.y;
	vertices[5] = sptwo.z;

	vertices[6] = spthree.x;
	vertices[7] = spthree.y;
	vertices[8] = spthree.z;

	canvas = canvas_ptr;
	screen = screen_ptr;

	for (int i = 0; i < 3; i++){
		CanvasPoint cp = position_normalized(vertices[3*i], vertices[3*i+1], vertices[3*i+2]);
		cp.x = rescale(cp.x, canvas->left, canvas->right, screen->left, screen->right);
		cp.y = rescale(cp.y, canvas->bottom, canvas->up, screen->bottom, screen->up);
		canvas_vertices.push_back(cp);
	};

	length_first_third = norm_three(vertices[6] - vertices[0], vertices[7] - vertices[1], vertices[8] - vertices[2]);
	length_first_second = norm_three(vertices[3] - vertices[0], vertices[4] - vertices[1], vertices[5] - vertices[2]);
	length_second_third = norm_three(vertices[6] - vertices[3], vertices[7] - vertices[4], vertices[8] - vertices[5]);

	this->colors[0] = 255;
	this->colors[1] = 255;
	this->colors[2] = 255;

	// cout << "triangle constructed" << endl;
};

void Triangle::rotate(double angle, SpacePoint sp, int axis){
	std::array<double, 9> matrix;
	if (axis == 0){
		create_rotation_matrix_around_x(angle, matrix);
	} else if(axis == 1){
		create_rotation_matrix_around_y(angle, matrix);
	} else if(axis == 2){
		create_rotation_matrix_around_z(angle, matrix);
	};

	this->rotate_with_matrix(matrix, sp);
};

void Triangle::move(SpacePoint sp){
	vertices[0] += sp.x;
	vertices[3] += sp.x;
	vertices[6] += sp.x;

	vertices[1] += sp.y;
	vertices[4] += sp.y;
	vertices[7] += sp.y;

	vertices[2] += sp.z;
	vertices[5] += sp.z;
	vertices[8] += sp.z;
};

void Triangle::rotate_with_matrix(std::array<double, 9> &matrix, SpacePoint sp){
	std::array<double, 9> shifts;

	for (int i = 0; i < 3; i++){
		shifts[3*i] = vertices[3*i] - sp.x;
		shifts[3*i+1] = vertices[3*i+1] - sp.y;
		shifts[3*i+2] = vertices[3*i+2] - sp.z;
	};

	apply_matrix_to_vertices(shifts, matrix);

	for (int i = 0; i < 3; i++){
		vertices[3*i] = sp.x + shifts[3*i];
		vertices[3*i+1] = sp.y + shifts[3*i+1];
		vertices[3*i+2] = sp.z + shifts[3*i+2];

		project_vertex(i);
	};
};

void Triangle::rotate_around_vertex_with_angle(double angle, int vert, int axis){
	assert(vert > -1 and vert < 3);
	this->rotate(angle, {vertices[3*vert], vertices[3*vert+1], vertices[3*vert+2]}, axis);
};

void Triangle::rotate_around_vertex_with_matrix(int vert, std::array<double, 9> &matrix){
	SpacePoint shift;

	for (int i = (vert+1)%3; i != vert; i = (i+1)%3){
		cout << "currently considering vertex " << i << endl;
		shift.x = vertices[3*i] - vertices[3*vert];
		shift.y = vertices[3*i+1] - vertices[3*vert+1];
		shift.z = vertices[3*i+2] - vertices[3*vert+2];

		print_matrix(matrix);
		cout << "shifts" << endl;
		print_sp(shift);
		rotate_space_point(matrix, shift);

		print_sp(shift);

		vertices[3*i] = vertices[3*vert] + shift.x;
		vertices[3*i+1] = vertices[3*vert+1] + shift.y;
		vertices[3*i+2] = vertices[3*vert+2] + shift.z;

		project_vertex(i);
	};
};

void Triangle::project_vertex(int i){
	canvas_vertices[i] = position_normalized(vertices[3*i], vertices[3*i+1], vertices[3*i+2]);
	canvas_vertices[i].x = rescale(canvas_vertices[i].x, canvas->left, canvas->right, screen->left, screen->right);
	canvas_vertices[i].y = rescale(canvas_vertices[i].y, canvas->bottom, canvas->up, screen->bottom, screen->up);
};

void Triangle::move_vertice(int i, double dx, double dy, double dz){
	vertices[3*i] += dx;
	vertices[3*i+1] += dy;
	vertices[3*i+2] += dz;

	project_vertex(i);
};

void Triangle::set_colors(int r, int g, int b){
	this->colors[0] = r;
	this->colors[1] = g;
	this->colors[2] = b;
};

// TODO add depth map once you're sure this one works
void Triangle::fill_on_canvas_moving_line(SDL_Renderer* grend, std::vector<double>* depth_map_ptr, double step, bool verbose){
	SpacePoint onethree_vec, twothree_vec;
	SpacePoint curr_pt_inside, curr_pt_start, curr_pt_end, curr_direction;
	CanvasPoint cp;

	int n = (int) (length_first_third / step);
	int n_internal;
	double other_step = step * length_second_third / length_first_third;
	double depth;

	onethree_vec.x = vertices[6] - vertices[0];
	onethree_vec.y = vertices[7] - vertices[1];
	onethree_vec.z = vertices[8] - vertices[2];

	normalize_vector_inplace(onethree_vec);

	twothree_vec.x = vertices[6] - vertices[3];
	twothree_vec.y = vertices[7] - vertices[4];
	twothree_vec.z = vertices[8] - vertices[5];

	normalize_vector_inplace(twothree_vec);

	curr_pt_start = {vertices[0], vertices[1], vertices[2]};
	curr_pt_end = {vertices[3], vertices[4], vertices[5]};

    SDL_SetRenderDrawColor( grend, colors[0], colors[1], colors[2], 0xFF );

    if (verbose){
		cout << "DRIVERS CHECK BEFORE" << endl;
		print_sp(curr_pt_start);
		print_sp(curr_pt_end);
	};

	for (int i = 0; i < n; i++){

		n_internal = (int) (norm_diff_sp(curr_pt_start, curr_pt_end)/step); 
		if (verbose){
			cout << "internal length: " << n_internal << endl;
		}
		normalize_vector({curr_pt_end.x - curr_pt_start.x, curr_pt_end.y - curr_pt_start.y, curr_pt_end.z - curr_pt_start.z}, curr_direction);
		curr_pt_inside = curr_pt_start;
		for (int j = 0; j < n_internal; j++){

			push_space_point_by_scalar(curr_pt_inside, curr_direction, step);
			cp = position_normalized(curr_pt_inside.x, curr_pt_inside.y, curr_pt_inside.z);
			cp.x = rescale(cp.x, canvas->left, canvas->right, screen->left, screen->right);
			cp.y = rescale(cp.y, canvas->bottom, canvas->up, screen->bottom, screen->up);

			depth = get_value_from_depth_map(depth_map_ptr, this->screen, cp.x, cp.y);
			if (curr_pt_inside.z < depth){
				SDL_RenderDrawPoint(grend, cp.x, cp.y);
				insert_value_to_depth_map(depth_map_ptr, this->screen, cp.x, cp.y, curr_pt_inside.z);
			};
		};

		push_space_point_by_scalar(curr_pt_start, onethree_vec, step);
		push_space_point_by_scalar(curr_pt_end, twothree_vec, other_step);
	};

	if (verbose){
		// they should arrive at the same point, so this is strange
		cout << "DRIVERS CHECK AFTER" << endl;
		print_sp(curr_pt_start);
		print_sp(curr_pt_end);
		cout << endl;
	};
};

void Triangle::fill_on_canvas_one_side(SDL_Renderer *grend, std::vector<double>* depth_map_ptr, int n_steps, int vertex_one, int vertex_two){
	assert(vertex_one != vertex_two);
	assert(vertex_one > -1 and vertex_one < 4);
	assert(vertex_two > -1 and vertex_two < 4);

	double currx, curry, currz, shift_x, shift_y, shift_z, depth;
	CanvasPoint cp;

	currx = vertices[3*vertex_one];
	curry = vertices[3*vertex_one+1];
	currz = vertices[3*vertex_one+2];

	shift_x = (vertices[3*vertex_two] - currx) / n_steps;
	shift_y = (vertices[3*vertex_two+1] - curry) / n_steps;
	shift_z = (vertices[3*vertex_two+2] - currz) / n_steps;

	for (int i = 0; i < n_steps; i++){
		cp = position_normalized(currx, curry, currz);
		cp.x = rescale(cp.x, canvas->left, canvas->right, screen->left, screen->right);
		cp.y = rescale(cp.y, canvas->bottom, canvas->up, screen->bottom, screen->up);

		depth = get_value_from_depth_map(depth_map_ptr, this->screen, cp.x, cp.y);

		if (currz < depth){
			SDL_RenderDrawPoint(grend, cp.x, cp.y);
			insert_value_to_depth_map(depth_map_ptr, this->screen, cp.x, cp.y, currz);
		};

		currx += shift_x;
		curry += shift_y;
		currz += shift_z;
	};

};

SpacePoint Triangle::get_vertex_as_sp(int i_vertex){
	assert(i_vertex > -1 and i_vertex < 3);

	SpacePoint sp;
	sp.x = this->vertices[3*i_vertex];
	sp.y = this->vertices[3*i_vertex+1];
	sp.z = this->vertices[3*i_vertex+2];

	return sp;
};

void Triangle::print_vertices(){
	for (int i = 0; i < 3; i++){
		cout << vertices[3*i] << ", " << vertices[3*i+1] << ", " << vertices[3*i+2] << endl;
	};
};

void Triangle::print_canvas_vertices(){
	for (int i = 0; i < 3; i++){
		cout << this->canvas_vertices[i].x << ", " << this->canvas_vertices[i].y << endl;
	};
};

void Triangle::print_lengths(){
	cout << "13: " << length_first_third << endl << "12: " << length_first_second << endl << "23: " << length_second_third << endl;
};

void Triangle::print_canvas_lengths(){
	cout << "12: " << norm_diff_cp(canvas_vertices[0], canvas_vertices[1]) << endl << "13: " << norm_diff_cp(canvas_vertices[0], canvas_vertices[2]) << endl;
	cout << "23: " << norm_diff_cp(canvas_vertices[2], canvas_vertices[1]) << endl;
};

CanvasPoint convert_to_depth_map_coord(SpacePoint sp, FrameCoords* canvas, FrameCoords* screen){
	CanvasPoint cp;
	cp = position_normalized(sp.x, sp.y, sp.z);
	cp.x = rescale(cp.x, canvas->left, canvas->right, screen->left, screen->right);
	cp.y = rescale(cp.y, canvas->bottom, canvas->up, screen->bottom, screen->up);
	return cp;
};

void Rectangle::fill_on_canvas_with_depth_map(SDL_Renderer* grend, std::vector<double> *depth_map_ptr){
	SpacePoint curr_pt_side, curr_pt_inside;
	CanvasPoint cp;
	curr_pt_side = sp; // not sure if this is copied
	curr_pt_inside = sp;

	double depth(0);

    SDL_SetRenderDrawColor( grend, colors[0], colors[1], colors[2], 0xFF );

	for (int i = 0; i < this->n_steps_width; i++){
		for (int j = 0; j < this->n_steps_height; j++){
			cp = position_normalized(curr_pt_inside.x, curr_pt_inside.y, curr_pt_inside.z);
			cp.x = rescale(cp.x, canvas->left, canvas->right, screen->left, screen->right);
			cp.y = rescale(cp.y, canvas->bottom, canvas->up, screen->bottom, screen->up);
			push_space_point_by_scalar(curr_pt_inside, height_vector_normalized, this->step);
			depth = get_value_from_depth_map(depth_map_ptr, this->screen, cp.x, cp.y);
			if (curr_pt_inside.z < depth){
				SDL_RenderDrawPoint(grend, cp.x, cp.y);
				insert_value_to_depth_map(depth_map_ptr, this->screen, cp.x, cp.y, curr_pt_inside.z);
			};
		};

		push_space_point_by_scalar(curr_pt_side, width_vector_normalized, this->step);
		curr_pt_inside = curr_pt_side;
	};
};


// first generate the triangles in canonical space and then rotate them to the desired hyperplane, 
// otherwise you need to invert a matrix to change basis which is annoying

void orthogonalize_vectors(SpacePoint &vecone, SpacePoint &vectwo, SpacePoint &vecthree){
	normalize_vector_inplace(vecone);
	normalize_vector_inplace(vectwo);
	normalize_vector_inplace(vecthree);

	double scalard_prod_onetwo = scalar_product(vecone, vectwo);
	vectwo = add_space_points( multiply(vecone, -scalard_prod_onetwo), vectwo );
	normalize_vector_inplace(vectwo);

	double scalard_prod_twothree = scalar_product(vectwo, vecthree);
	double scalard_prod_onethree = scalar_product(vecone, vecthree);
	vecthree = add_space_points(vecthree, add_space_points( multiply(vecone, -scalard_prod_onethree), multiply(vectwo, - scalard_prod_twothree) ) );
	normalize_vector_inplace(vecthree);
};

void put_vector_in_a_matrix(std::array<double, 9> &matrix, SpacePoint &vecone, SpacePoint &vectwo, SpacePoint &vecthree, bool transpose){
	if (transpose){
		matrix[0] = vecone.x;
		matrix[3] = vecone.y;
		matrix[6] = vecone.z;
		matrix[1] = vectwo.x;
		matrix[4] = vectwo.y;
		matrix[7] = vectwo.z;
		matrix[2] = vecthree.x;
		matrix[5] = vecthree.y;
		matrix[8] = vecthree.z;
	} else {
		matrix[0] = vecone.x;
		matrix[1] = vecone.y;
		matrix[2] = vecone.z;
		matrix[3] = vectwo.x;
		matrix[4] = vectwo.y;
		matrix[5] = vectwo.z;
		matrix[6] = vecthree.x;
		matrix[7] = vecthree.y;
		matrix[8] = vecthree.z;
	}
};

Disc::Disc(int nr, double radius, SpacePoint center, FrameCoords* canvas, FrameCoords* screen){
	triangles_nr = nr;
	// hyperplane_vecone = vecone;
	// hyperplane_vectwo = vectwo;
	radius = radius;
	this->center = center;
	// not used yet

	// SpacePoint vecthree;
	// vecthree.x = 2*vecone.x + vectwo.x;
	// vecthree.y = vectwo.y;
	// vecthree.z = vecone.x - vectwo.z;
	// one checks that this vector is independent from the other two
	// orthogonalize_vectors(vecone, vectwo, vecthree);
	
	// below right now is not important
	// put_vector_in_a_matrix(this->change_of_basis_matrix, vecone, vectwo, vecthree, 0); // it's not transposed because it's going to be inverse !

	// cout << "matrix of a change of basis:" << endl;
	// print_matrix(this->change_of_basis_matrix);

	angle = 2*3.14 / nr;
	create_rotation_matrix_around_z(-angle/2, this->rotation_matrix);

	SpacePoint curr_vec_top_left, curr_vec_top_right;
	curr_vec_top_left = {0, radius, 0};
	rotate_space_point(this->rotation_matrix, curr_vec_top_left);
	curr_vec_top_right = {0, radius, 0};
	create_rotation_matrix_around_z(angle/2, this->rotation_matrix);
	rotate_space_point(this->rotation_matrix, curr_vec_top_right);
	create_rotation_matrix_around_z(angle, this->rotation_matrix);

	// print_sp(curr_vec_top_left);
	// print_sp(curr_vec_top_right);

	SpacePoint tempone, temptwo;

	for (int i = 0; i < triangles_nr; i++){
		this->triangles.push_back(Triangle(this->center, add_space_points(center, curr_vec_top_left), add_space_points(center, curr_vec_top_right), canvas, screen));

		rotate_space_point(this->rotation_matrix, curr_vec_top_left);
		rotate_space_point(this->rotation_matrix, curr_vec_top_right);
	};

	// rotation to the desired hyperplane goes here
	// for (int i = 0; i < triangles_nr; i++){
	// 	this->triangles[i].rotate_around_vertex_with_matrix(0, this->change_of_basis_matrix);
	// }
};

void Disc::fill_on_canvas(SDL_Renderer *gRenderer, std::vector<double>* depth_map_ptr, bool verbose = 0){
	for (int i = 0; i < this->triangles_nr; i++){
		this->triangles[i].fill_on_canvas_moving_line(gRenderer, depth_map_ptr, 0.5, verbose);
	}
};

void Disc::move(SpacePoint sp){
	add_sp(this->center, sp);
	for (int i = 0; i < this->triangles_nr; i++){
		this->triangles[i].move(sp);
	};
};

void Disc::fill_on_canvas_border(SDL_Renderer *gRenderer, std::vector<double>* depth_map_ptr, bool verbose = 0){
	for (int i = 0; i < this->triangles_nr; i++){
		// cout << "triangle in a disk: " << i << endl;
		this->triangles[i].fill_on_canvas_one_side(gRenderer, depth_map_ptr, 100, 1, 2);
	};
};

void Disc::print_triangles(){
	for (int i = 0; i < this->triangles_nr;i++){
		cout << "triangle nr " << i << endl;
		this->triangles[i].print_vertices();
		cout << endl;
	}
};

void Disc::print_triangles_on_canvas(){
	for (int i = 0; i < this->triangles_nr;i++){
		cout << "triangle nr " << i << endl;
		this->triangles[i].print_canvas_vertices();
		cout << endl;
	}
};

void Disc::rotate(double angle, SpacePoint sp, int axis){
	for (int i = 0;i < this->triangles_nr; i++){
		this->triangles[i].rotate(angle, sp, axis);
	};
};


Torus::Torus(SpacePoint center, double bigradius, double smallradius, 
	int n_d, int n_tr, double anglex, double angley, double anglez, 
	FrameCoords* canvas_ptr, FrameCoords* screen_ptr){

	this->inter_disc_angle = 6.28 / (double) n_d;
	this->smallradius = smallradius;
	this->bigradius = bigradius;

	for (int i = 0; i < n_d; i++){
		this->discs.push_back(Disc(n_tr, smallradius, center, canvas_ptr, screen_ptr));
		this->discs[i].rotate(3.14/2, center, 1);
		this->discs[i].move({0, (-1)*bigradius, 0});
		this->discs[i].rotate(i*inter_disc_angle, center, 2);
	};

	SpacePoint vertex_one, vertex_two, vertex_three, vertex_four;	
	for (int i = 1; i < n_d; i++){
		for (int j = 0; j < n_tr; j++){
			vertex_one = this->discs[i].triangles[j].get_vertex_as_sp(1);
			vertex_two = this->discs[i].triangles[j].get_vertex_as_sp(2);
			vertex_three = this->discs[i-1].triangles[j].get_vertex_as_sp(1);
			vertex_four = this->discs[i-1].triangles[j].get_vertex_as_sp(2);

			this->triangles_to_paint.push_back(Triangle(vertex_one, vertex_two, vertex_three, canvas_ptr, screen_ptr));
			this->triangles_to_paint.push_back(Triangle(vertex_two, vertex_four, vertex_three, canvas_ptr, screen_ptr));
		};

		// separate treatment for a final disc
	};

	for (int j = 0; j < n_tr; j++){
		vertex_one = this->discs[0].triangles[j].get_vertex_as_sp(1);
		vertex_two = this->discs[0].triangles[j].get_vertex_as_sp(2);
		vertex_three = this->discs[n_d-1].triangles[j].get_vertex_as_sp(1);
		vertex_four = this->discs[n_d-1].triangles[j].get_vertex_as_sp(2);

		this->triangles_to_paint.push_back(Triangle(vertex_one, vertex_two, vertex_three, canvas_ptr, screen_ptr));
		this->triangles_to_paint.push_back(Triangle(vertex_two, vertex_four, vertex_three, canvas_ptr, screen_ptr));
	}

	torus_canvas_ptr = canvas_ptr;
	torus_screen_ptr = screen_ptr;
	// depth_map_ptr = depth_map_ptr;
	this->n_discs = n_d;
	this->n_triangles = n_tr;
	this->center = center;
	this->n_triagnles_to_paint = this->triangles_to_paint.size();
};

void Torus::fill_on_canvas_skeleton(SDL_Renderer* gRenderer, std::vector<double>* depth_map_ptr, int n_steps = 100){
	// cout << "n disks while painting " << this->n_discs << endl;
	SDL_SetRenderDrawColor(gRenderer, this->colors_edges[0], this->colors_edges[1], this->colors_edges[2], 255); // is this correct ?

	for (int i = 0; i < this->n_discs; i++){
		// cout << "disk " << i << endl;
		this->discs[i].fill_on_canvas_border(gRenderer, depth_map_ptr);
	};

	for (int i = 1; i < this->n_discs; i++){
		// cout << "painting lines part, disk: " << i << endl;
		for (int j = 0; j < this->n_triangles; j++){
			paint_line_between_points(this->discs[i].triangles[j].get_vertex_as_sp(1), this->discs[i-1].triangles[j].get_vertex_as_sp(1), n_steps, gRenderer,
				depth_map_ptr, torus_canvas_ptr, torus_screen_ptr);
		};
	};

	for (int j = 0; j < this->n_triangles; j++){
		paint_line_between_points(this->discs[0].triangles[j].get_vertex_as_sp(1), this->discs[this->n_discs-1].triangles[j].get_vertex_as_sp(1), n_steps, gRenderer,
				depth_map_ptr, torus_canvas_ptr, torus_screen_ptr);
	}
};

void Torus::fill_on_canvas_full(SDL_Renderer* gRenderer, std::vector<double>* depth_map_ptr, double step){
	// cout << "step: " << step << endl;
	for (int i = 0; i < this->n_triagnles_to_paint; i++){
		this->triangles_to_paint[i].fill_on_canvas_moving_line(gRenderer, depth_map_ptr, step, 0);
	};
};

void Torus::fill_on_canvas_full_partial(SDL_Renderer* gRenderer, std::vector<double>* depth_map_ptr, int disc, double step){
	for (int j = 2*disc*this->n_triangles; j < 2*(disc+1)*this->n_triangles; j++){
		this->triangles_to_paint[j].fill_on_canvas_moving_line(gRenderer, depth_map_ptr, step, 0);
	};
};

void Torus::rotate(double angle, int axis){
	for (int i = 0; i < this->n_discs; i++){
		this->discs[i].rotate(angle, this->center, axis);
	};

	for (int i = 0; i < this->n_triagnles_to_paint; i++){
		this->triangles_to_paint[i].rotate(angle, this->center, axis);
	}
};

void Torus::insert_value_array_static(Array* vals){
	if (vals->dimensions[0] != this->n_discs or vals->dimensions[1] != this->n_triangles){
		// LEARN HOW TO RAISE AN ERROR
	};
	this->values = vals;
};

void Torus::insert_value_array_time(Array* vals){
	if (vals->dimensions[1] != this->n_discs or vals->dimensions[2] != this->n_triangles){
		// LEARN HOW TO RAISE AN ERROR
		cout << "PROBLEM WITH DIMENSIONS" << endl;
	};
	this->values = vals;
};

void Torus::set_color_edges(int r, int g, int b){
	this->colors_edges[0] = r;
	this->colors_edges[1] = g;
	this->colors_edges[2] = b;
};

void Torus::set_colors_to_fill(int rf, int gf, int bf, int rs, int gs, int bs){
	this->colors_fill[0] = rf;
	this->colors_fill[1] = gf;
	this->colors_fill[2] = bf;
	this->colors_fill[3] = rs;
	this->colors_fill[4] = gs;
	this->colors_fill[5] = bs;
};

void Torus::set_colors_with_array_static(){
	double intensity(0);
	for (int i = 0; i < this->n_discs; i++){
		for (int j = 0; j <- this->n_triangles; j++){
			intensity = this->values->get_value(i, j);

			this->triangles_to_paint[2*i * this->n_triangles + 2*j].set_colors(
				(int)(this->colors_fill[0] + intensity * (this->colors_fill[3] - this->colors_fill[0])), 
				(int)(this->colors_fill[1] + intensity * (this->colors_fill[4] - this->colors_fill[1])), 
				(int)(this->colors_fill[2] + intensity * (this->colors_fill[5] - this->colors_fill[2]))
				);

			this->triangles_to_paint[2*i * this->n_triangles + 2*j+1].set_colors(
				(int)(this->colors_fill[0] + intensity * (this->colors_fill[3] - this->colors_fill[0])), 
				(int)(this->colors_fill[1] + intensity * (this->colors_fill[4] - this->colors_fill[1])), 
				(int)(this->colors_fill[2] + intensity * (this->colors_fill[5] - this->colors_fill[2]))
				);
		};
	};
};

void Torus::set_colors_with_array_time_idx(int time, bool verbose = 0){
	double intensity(0);
	cout << "setting colors " << endl;
	cout << "discs triangles " << this->n_discs << ", " << this->n_triangles << endl;

	int r(0),g(0),b(0);

	for (int i = 0; i < this->n_discs; i++){
		for (int j = 0; j < this->n_triangles; j++){
			intensity = this->values->get_value(time, i, j);
			// cout << "intensity: " << intensity << endl;
			this->triangles_to_paint[2*i * this->n_triangles + 2*j].set_colors(
				(int)(this->colors_fill[0] + intensity * (this->colors_fill[3] - this->colors_fill[0])), 
				(int)(this->colors_fill[1] + intensity * (this->colors_fill[4] - this->colors_fill[1])), 
				(int)(this->colors_fill[2] + intensity * (this->colors_fill[5] - this->colors_fill[2]))
				);

			this->triangles_to_paint[2*i * this->n_triangles + 2*j+1].set_colors(
				(int)(this->colors_fill[0] + intensity * (this->colors_fill[3] - this->colors_fill[0])), 
				(int)(this->colors_fill[1] + intensity * (this->colors_fill[4] - this->colors_fill[1])), 
				(int)(this->colors_fill[2] + intensity * (this->colors_fill[5] - this->colors_fill[2]))
				);

			if (verbose){
				r += this->colors_fill[0] + intensity * (this->colors_fill[3] - this->colors_fill[0]);
				g += this->colors_fill[1] + intensity * (this->colors_fill[4] - this->colors_fill[1]);
				b += this->colors_fill[2] + intensity * (this->colors_fill[5] - this->colors_fill[2]);
			};
		};
	};

	if (verbose){
		r /= this->n_discs*this->n_triangles;
		g /= this->n_discs*this->n_triangles;
		b /= this->n_discs*this->n_triangles;
		cout << "average colors attributed: " << r << ", " << g << ", " << b << endl;
	}
};

// void paint_with_array_external(Array*){

// };

Box::Box(SpacePoint sp, double width, double height, double length, FrameCoords* canvas_ptr, FrameCoords* screen_ptr, std::vector<double>* depth_map_pointer){
	this->height = height;
	this->length = length;
	this->width = width;
	this->sp = sp;

	canvas = canvas_ptr;
	screen = screen_ptr;
	depth_map_ptr = depth_map_pointer;

	height_vector = {height, 0, 0};
	height_vector_normalized = {1, 0, 0};
	width_vector = {0, width, 0};
	width_vector_normalized = {0, 1, 0};
	length_vector = {0, 0, length};
	length_vector_normalized = {0, 0, 1};

	cout << "constructing a box!" << endl;

	// TODO rotations, in fact you can have just two separate points, and the rest fix with good choice of vectors
	rectangles[0] = Rectangle(sp, height_vector, width_vector, canvas_ptr, screen_ptr);
	rectangles[0].set_colors(255, 0, 0);
	rectangles[1] = Rectangle(sp, width_vector, length_vector, canvas_ptr, screen_ptr);
	rectangles[1].set_colors(255, 255, 0);
	rectangles[2] = Rectangle(sp, height_vector, length_vector, canvas_ptr, screen_ptr);
	rectangles[2].set_colors(255, 255, 255);

	rectangles[3] = Rectangle({sp.x + height, sp.y + width, sp.z + length}, multiply(height_vector, -1), multiply(width_vector, -1), canvas_ptr, screen_ptr);
	rectangles[3].set_colors(0, 255, 0);
	rectangles[4] = Rectangle({sp.x + height, sp.y + width, sp.z + length}, multiply(width_vector, -1), multiply(length_vector, -1), canvas_ptr, screen_ptr);
	rectangles[4].set_colors(0, 255, 255);
	rectangles[5] = Rectangle({sp.x + height, sp.y + width, sp.z + length}, multiply(height_vector, -1), multiply(length_vector, -1), canvas_ptr, screen_ptr);
	rectangles[5].set_colors(255, 0, 255);
};

void Box::rotate_inplace(double angle, int axis){
	for (int i = 0; i < 6; i++){
		this->rectangles[i].rotate_around(angle, sp, axis);
	};
};

void Box::move(SpacePoint mv){
	push_space_point(this->sp, mv);
	for (int i = 0; i < 6; i++){
		push_space_point(rectangles[i].sp, mv);
	};
};

void Box::fill_on_canvas(SDL_Renderer* grend){
	for (int i = 0; i < 6; i++){
		this->rectangles[i].fill_on_canvas_with_depth_map(grend, depth_map_ptr);
	};
};

void fill_vector(std::vector<double> &vec, double scalar){
	for (int i = 0; i < vec.size(); i++){
		vec[i] = scalar;
	}
};