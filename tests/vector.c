#include "CUnit/CUnit.h"
#include <CUnit/Basic.h>

#include "logger.h"
#include "vector.h"

#define M_PI 3.14159265358979323846

float x = 0.0;
float y = 1.0;
float z = 2.0;
float w = 3.0;

void test_create()
{
	vec v1 = NULL;
	vec v2 = NULL;
	vec v3 = NULL;
	vec v4 = NULL;

	v1 = create_vec(1);
	v2 = create_vec2(x, y);
	v3 = create_vec3(x, y, z);
	v4 = create_vec4(x, y, z, w);

	CU_ASSERT(v1 != NULL);
	CU_ASSERT(v2 != NULL);
	CU_ASSERT(v3 != NULL);
	CU_ASSERT(v4 != NULL);

	CU_ASSERT(vec_get_size(v1) == 1);
	CU_ASSERT(vec_get_size(v2) == 2);
	CU_ASSERT(vec_get_size(v3) == 3);
	CU_ASSERT(vec_get_size(v4) == 4);

	CU_ASSERT(vec_get_x(v1) == 0.0);
	CU_ASSERT(vec_get_x(v2) == x);
	CU_ASSERT(vec_get_x(v3) == x);
	CU_ASSERT(vec_get_x(v4) == x);

	CU_ASSERT(vec_get_y(v2) == y);
	CU_ASSERT(vec_get_y(v3) == y);
	CU_ASSERT(vec_get_y(v4) == y);

	CU_ASSERT(vec_get_z(v3) == z);
	CU_ASSERT(vec_get_z(v4) == z);

	CU_ASSERT(vec_get_w(v4) == w);

	free_vec(v1); free_vec(v2); free_vec(v3); free_vec(v4);
}

void test_copy()
{
	vec original = create_vec4(1.1, 2.2, 3.3, 4.4);
	vec copy = vec_copy(original);

	CU_ASSERT_PTR_NOT_NULL(copy);
	CU_ASSERT_TRUE(vec_equal(original, copy));

	vec_set_x(original, 9.9);
	CU_ASSERT_FALSE(vec_equal(original, copy));

	vec_copy_inplace(copy, original);
	CU_ASSERT_TRUE(vec_equal(original, copy));

	free_vec(original); free_vec(copy);
}


void test_same_size()
{
	vec u1 = create_vec(1);
	vec v1 = create_vec(1);

	vec u2 = create_vec2(x, y);
	vec v2 = create_vec2(x, y);

	vec u3 = create_vec3(x, y, z);
	vec v3 = create_vec3(x, y, z);

	vec u4 = create_vec4(x, y, z, w);
	vec v4 = create_vec4(x, y, z, w);

	vec u7 = create_vec(7);
	vec v7 = create_vec(7);

	CU_ASSERT(vec_get_size(u1) == vec_get_size(v1));
	CU_ASSERT(vec_get_size(u2) == vec_get_size(v2));
	CU_ASSERT(vec_get_size(u3) == vec_get_size(v3));
	CU_ASSERT(vec_get_size(u4) == vec_get_size(v4));
	CU_ASSERT(vec_get_size(u7) == vec_get_size(v7));

	CU_ASSERT(vec_get_size(u1) != vec_get_size(v2));
	CU_ASSERT(vec_get_size(u2) != vec_get_size(v3));
	CU_ASSERT(vec_get_size(u3) != vec_get_size(v4));
	CU_ASSERT(vec_get_size(u4) != vec_get_size(v7));
	CU_ASSERT(vec_get_size(u7) != vec_get_size(v1));


	free_vec(u1); free_vec(v1);
	free_vec(u2); free_vec(v2);
	free_vec(u3); free_vec(v3);
	free_vec(u4); free_vec(v4);
	free_vec(u7); free_vec(v7);
}

void test_equal()
{
	float buf[5] = {8.0, 7.5, 6.0, 5.5, 2.3};

	vec u = create_vec(5);
	vec v = create_vec(5);

	vec_set_values(u, buf, vec_get_size(u));
	vec_set_values(v, buf, vec_get_size(v));

	vec u2 = create_vec2(x, y);
	vec v2 = create_vec2(x, y);

	vec u3 = create_vec3(x, y, z);
	vec v3 = create_vec3(x, y, z);

	vec u4 = create_vec4(x, y, z, w);
	vec v4 = create_vec4(x, y, z, w);

	CU_ASSERT(vec_equal(u, v) == true);
	CU_ASSERT(vec_equal(u2, v2) == true);
	CU_ASSERT(vec_equal(u3, v3) == true);
	CU_ASSERT(vec_equal(u4, v4) == true);

	CU_ASSERT(vec_equal(u, v2) == false);
	CU_ASSERT(vec_equal(u, v2) == false);
	CU_ASSERT(vec_equal(u3, v4) == false);
	CU_ASSERT(vec_equal(u4, v3) == false);

	free_vec(u); free_vec(v); free_vec(u2); free_vec(v2);
	free_vec(u3); free_vec(v3); free_vec(u4); free_vec(v4);
}

void test_vec_length()
{
	vec v = create_vec3(3.0, 4.0, 0.0);
	CU_ASSERT_DOUBLE_EQUAL(vec_length(v), 5.0, 0.0001);
	
	vec zero = create_vec2(0.0, 0.0);
	CU_ASSERT_DOUBLE_EQUAL(vec_length(zero), 0.0, 0.0001);
	
	free_vec(v); free_vec(zero);
}

void test_vec_dist()
{
	vec u = create_vec2(1.0, 1.0);
	vec v = create_vec2(4.0, 5.0); // Distance = sqrt(3^2 + 4^2) = 5

	CU_ASSERT_DOUBLE_EQUAL(vec_dist(u, v), 5.0, 0.0001);

	free_vec(u); free_vec(v);
}

void test_vec_dot()
{
	vec u = create_vec3(1.0, 2.0, 3.0);
	vec v = create_vec3(4.0, 5.0, 6.0); // 1*4 + 2*5 + 3*6 = 4 + 10 + 18 = 32

	CU_ASSERT_DOUBLE_EQUAL(vec_dot(u, v), 32.0, 0.0001);

	free_vec(u); free_vec(v);
}

void test_vec_add()
{
	vec u = create_vec2(1.0, 2.0);
	vec v = create_vec2(10.0, 20.0);
	vec res = vec_add(u, v);
	
	CU_ASSERT_PTR_NOT_NULL(res);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(res), 11.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(res), 22.0, 0.0001);
	
	free_vec(u); free_vec(v); free_vec(res);
}

void test_vec_substract()
{
	vec u = create_vec2(10.0, 20.0);
	vec v = create_vec2(2.0, 3.0);
	vec res = vec_substract(u, v);
	
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(res), 8.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(res), 17.0, 0.0001);
	
	free_vec(u); free_vec(v); free_vec(res);
}

void test_vec_scale()
{
	vec u = create_vec2(2.0, -3.0);
	vec res = vec_scale(u, 3.0);
	
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(res), 6.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(res), -9.0, 0.0001);
	
	free_vec(u); free_vec(res);
}

void test_vec_normalize()
{
	vec v = create_vec2(3.0, 4.0);
	vec res = vec_normalize(v);
	
	CU_ASSERT_DOUBLE_EQUAL(vec_length(res), 1.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(res), 0.6, 0.0001); // 3/5
	
	free_vec(v); free_vec(res);
}

void test_vec_add_inplace()
{
	vec u = create_vec2(1.0, 1.0);
	vec v = create_vec2(2.0, 2.0);

	vec_add_inplace(u, v);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(u), 3.0, 0.0001);

	free_vec(u); free_vec(v);
}

void test_vec_substract_inplace()
{
	vec u = create_vec2(5.0, 5.0);
	vec v = create_vec2(1.0, 2.0);

	vec_substract_inplace(u, v);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(u), 4.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(u), 3.0, 0.0001);

	free_vec(u); free_vec(v);
}

void test_vec_scale_inplace()
{
	vec u = create_vec2(10.0, 5.0);

	vec_scale_inplace(u, 0.5);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(u), 5.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(u), 2.5, 0.0001);

	free_vec(u);
}

void test_vec_normalize_inplace()
{
	vec u = create_vec3(0.0, 10.0, 0.0);

	vec_normalize_inplace(u);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(u), 1.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_length(u), 1.0, 0.0001);

	free_vec(u);
}

void test_mismatched_sizes()
{
	LOG_INFO(" Testing invalid vec size manipulation, please ignore the errors messages !");
	LOG(" - - - - - - - - - - - - - - - - - - - - - - -								  ");

	vec v2 = create_vec2(1.0, 1.0);
	vec v3 = create_vec3(1.0, 1.0, 1.0);

	CU_ASSERT_PTR_NULL(vec_add(v2, v3));
	CU_ASSERT_PTR_NULL(vec_substract(v2, v3));

	CU_ASSERT_DOUBLE_EQUAL(vec_dot(v2, v3), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_dist(v2, v3), 0.0, 0.0001);

	free_vec(v2); free_vec(v3);

	LOG(" - - - - - - - - - - - - - - - - - - - - - - -	");
	LOG_INFO(" Testing invalid vec size manipulation, END.");
}

void test_zero_vector()
{

	vec zero = create_vec3(0.0, 0.0, 0.0);
	vec res = vec_normalize(zero);

	CU_ASSERT_TRUE(vec_length(res) == 0.0);

	vec_normalize_inplace(zero);
	CU_ASSERT_DOUBLE_EQUAL(vec_length(zero), 0.0, 0.0001);

	free_vec(zero);
	free_vec(res);
}

void test_invalid_index()
{
	LOG_INFO(" Testing invalid indexes manipulation, please ignore the errors messages !");
	LOG(" - - - - - - - - - - - - - - - - - - - - - - -								 ");

	vec v = create_vec2(1.0, 2.0);

	CU_ASSERT_DOUBLE_EQUAL(vec_get_value(v, 5), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_z(v), 0.0, 0.0001);

	free_vec(v);
	
	LOG(" - - - - - - - - - - - - - - - - - - - - - - -	");
	LOG_INFO(" Testing invalid indexes manipulation, END.  ");
}

void test_null_ptrs()
{
	LOG_INFO(" Testing NULL pointers manipulation, please ignore the erros messages !.");
	LOG(" - - - - - - - - - - - - - - - - - - - - - - -							   ");

	vec v = create_vec2(1.0, 1.0);
	float buf[2] = {1.0, 2.0};

	vec_add_inplace(v, NULL);
	vec_add_inplace(NULL, v);
	vec_substract_inplace(v, NULL);
	vec_substract_inplace(NULL, NULL);
	vec_scale_inplace(NULL, 2.0);
	vec_normalize_inplace(NULL);
	vec_copy_inplace(v, NULL);
	vec_copy_inplace(NULL, v);

	CU_ASSERT_PTR_NULL(vec_add(NULL, v));
	CU_ASSERT_PTR_NULL(vec_substract(v, NULL));
	CU_ASSERT_PTR_NULL(vec_scale(NULL, 5.0));
	CU_ASSERT_PTR_NULL(vec_normalize(NULL));
	CU_ASSERT_PTR_NULL(vec_copy(NULL));

	CU_ASSERT_DOUBLE_EQUAL(vec_length(NULL), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_dist(NULL, v), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_dot(v, NULL), 0.0, 0.0001);
	CU_ASSERT_FALSE(vec_equal(NULL, v));
	CU_ASSERT_FALSE(vec_same_size(NULL, NULL));

	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(NULL), 0.0, 0.0001);
	CU_ASSERT_EQUAL(vec_get_size(NULL), 0);
	
	vec_set_x(NULL, 10.0);
	vec_set_values(NULL, buf, 2);
	
	free_vec(NULL);

	free_vec(v);
	
	LOG(" - - - - - - - - - - - - - - - - - - - - - - -");
	LOG_INFO(" Testing NULL pointers manipulation, END.");
}

void test_vec3_cross(void) {

	vec u = create_vec3(1.0, 0.0, 0.0);
	vec v = create_vec3(0.0, 1.0, 0.0);
	vec expected = create_vec3(0.0, 0.0, 1.0);
	
	vec res = vec3_cross(u, v);
	CU_ASSERT_PTR_NOT_NULL(res);
	CU_ASSERT_TRUE(vec_equal(res, expected));
	
	vec res_reverse = vec3_cross(v, u);
	vec_scale_inplace(res_reverse, -1);
	CU_ASSERT_TRUE(vec_equal(res, res_reverse));

	free_vec(u); free_vec(v); free_vec(expected);
	free_vec(res); free_vec(res_reverse);
}

void test_vec3_cross_inplace(void) {

	vec u = create_vec3(1.0, 2.0, 3.0);
	vec v = create_vec3(4.0, 5.0, 6.0);
	vec expected = create_vec3(-3.0, 6.0, -3.0);
	
	vec3_cross_inplace(u, v);
	
	CU_ASSERT_TRUE(vec_equal(u, expected));

	vec bad_v = create_vec(4);
	vec u_copy = vec_copy(u);
	
	vec3_cross_inplace(u, bad_v);
	CU_ASSERT_TRUE(vec_equal(u, u_copy));

	free_vec(u); free_vec(v); free_vec(expected);
	free_vec(bad_v); free_vec(u_copy);
}

void test_angles()
{
	vec u = create_vec2(1.0, 0.0);
	vec v = create_vec2(0.0, 1.0);
	CU_ASSERT_DOUBLE_EQUAL(vec_angle(u, v), M_PI / 2.0, 0.0001);

	vec v_neg = create_vec2(0.0, -1.0);
	CU_ASSERT_DOUBLE_EQUAL(vec2_angle_oriented(u, v), M_PI / 2.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec2_angle_oriented(u, v_neg), -M_PI / 2.0, 0.0001);

	vec u3 = create_vec3(1.0, 0.0, 0.0);
	vec v3 = create_vec3(0.0, 1.0, 0.0);
	vec axis = create_vec3(0.0, 0.0, 1.0);
	vec axis_inv = create_vec3(0.0, 0.0, -1.0);

	CU_ASSERT_DOUBLE_EQUAL(vec3_angle_oriented(u3, v3, axis), M_PI / 2.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec3_angle_oriented(u3, v3, axis_inv), -M_PI / 2.0, 0.0001);

	free_vec(u); free_vec(v); free_vec(v_neg);
	free_vec(u3); free_vec(v3); free_vec(axis); free_vec(axis_inv);
}

void test_vec2_rotate()
{
	vec v = create_vec2(1.0, 0.0);
	float angle = M_PI / 2.0;
	
	vec rotated = vec2_rotate(v, angle);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(rotated), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(rotated), 1.0, 0.0001);

	vec2_rotate_inplace(v, angle);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(v), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(v), 1.0, 0.0001);

	free_vec(v); free_vec(rotated);
}

void test_vec3_rotate()
{
	vec v = create_vec3(1.0, 0.0, 0.0);
	vec axis = create_vec3(0.0, 0.0, 1.0);
	
	vec res = vec3_rotate(v, axis, M_PI / 2.0);
	
	CU_ASSERT_DOUBLE_EQUAL(vec_get_x(res), 0.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_y(res), 1.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_get_z(res), 0.0, 0.0001);

	free_vec(v); free_vec(axis); free_vec(res);
}

void test_conversions()
{
	CU_ASSERT_DOUBLE_EQUAL(vec_deg_to_rad(180.0), M_PI, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_deg_to_rad(90.0), M_PI / 2.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_rad_to_deg(M_PI), 180.0, 0.0001);
	CU_ASSERT_DOUBLE_EQUAL(vec_rad_to_deg(M_PI / 4.0), 45.0, 0.0001);
}

int main()
{
	CU_initialize_registry();

	CU_pSuite suite_creation = CU_add_suite("Création vecteurs", 0, 0);
	CU_pSuite suite_bool = CU_add_suite("Opération booléennes", 0, 0);
	CU_pSuite suite_scal_op = CU_add_suite("Opération scalaires", 0, 0);
	CU_pSuite suite_arithm_op = CU_add_suite("Opération arithmétiques", 0, 0);
	CU_pSuite suite_angles_op = CU_add_suite("Opération sur angles", 0, 0);
	CU_pSuite suite_inplace_op = CU_add_suite("Opération 'inplace'", 0, 0);
	CU_pSuite suite_edge_cases = CU_add_suite("Effets de bords", 0, 0);

	// Test de création des vecteurs
	CU_add_test(suite_creation, "Création de vecteurs", test_create);
	CU_add_test(suite_creation, "Copy de vecteurs", test_copy);

	// Opération booléennes
	CU_add_test(suite_bool, "Taille des vecteurs", test_same_size);
	CU_add_test(suite_bool, "Egalité entre vecteurs", test_equal);

	// Opérations scalaires
	CU_add_test(suite_scal_op, "Normal vecteur", test_vec_length);
	CU_add_test(suite_scal_op, "Distances entre vecteurs", test_vec_dist);
	CU_add_test(suite_scal_op, "Produit entre vecteurs", test_vec_dot);

	// Opérations arithmétique
	CU_add_test(suite_arithm_op, "Additions vecteurs", test_vec_add);
	CU_add_test(suite_arithm_op, "Soustraction vecteurs", test_vec_substract);
	CU_add_test(suite_arithm_op, "Multiplication par un scalaire", test_vec_scale);
	CU_add_test(suite_arithm_op, "Normalisation de vecteur", test_vec_normalize);
	CU_add_test(suite_arithm_op, "Produit vectorielle", test_vec3_cross);

	// Opération sur angles
	CU_add_test(suite_angles_op, "Angle entre deux vecteurs", test_angles);
	CU_add_test(suite_angles_op, "Rotation sur vecteur de taille 2", test_vec2_rotate);
	CU_add_test(suite_angles_op, "Rotation sur vecteur de taille 3", test_vec3_rotate);
	CU_add_test(suite_angles_op, "Conversion degré radians", test_conversions);

	// Opérations "inplace"
	CU_add_test(suite_inplace_op, "Adddition inplace", test_vec_add_inplace);
	CU_add_test(suite_inplace_op, "Soustraction inplace", test_vec_substract_inplace);
	CU_add_test(suite_inplace_op, "Mult Scalaire inplace", test_vec_scale_inplace);
	CU_add_test(suite_inplace_op, "Normalisation inplace", test_vec_normalize_inplace);
	CU_add_test(suite_inplace_op, "Produit vectorielle", test_vec3_cross_inplace);

	// Tests effets de bords
	CU_add_test(suite_edge_cases, "Vecteur pas de même taille", test_mismatched_sizes);
	CU_add_test(suite_edge_cases, "Vecteur zéro", test_zero_vector);
	CU_add_test(suite_edge_cases, "Index invalid", test_invalid_index);
	CU_add_test(suite_edge_cases, "Pointeurs NULL", test_null_ptrs);

	CU_basic_run_tests();

	unsigned int ko_amount = CU_get_number_of_failures();

	CU_cleanup_registry();

	return (ko_amount  > 0) ? ko_amount  : 0;
}

