#include "CUnit/CUnit.h"
#include <CUnit/Basic.h>

void test_1()
{
	CU_ASSERT(3 + 2 == 5);
}


void test_2()
{
	CU_ASSERT(2 + 3 == 5);
}

void test_3()
{
	CU_ASSERT(5 + 0 == 5);
}

int main()
{
	CU_initialize_registry();

	CU_pSuite suite = CU_add_suite("mylib_tests", 0, 0);

	CU_add_test(suite, "test_1", test_1);
	CU_add_test(suite, "test_2", test_2);
	CU_add_test(suite, "test_3", test_3);

	CU_basic_run_tests();

	unsigned int ko_amount = CU_get_number_of_failures();

	CU_cleanup_registry();

	return (ko_amount  > 0) ? ko_amount  : 0;
}

