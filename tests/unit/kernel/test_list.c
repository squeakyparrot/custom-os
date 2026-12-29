/* standard libraries */
#include <stdint.h>

/* testing framework */
#include "third-party/unity/src/unity.h"

/* libraries to be tested */
#include "kernel/list.h"

/* Test Cases /////////////////////////////////////////////////////// */

void tc_list_001(void) {
  /* init a list */
  list_t list;
  list_init(&list);

  /* list count equals zero? */
  TEST_ASSERT_EQUAL_INT(0, list.count);

  /* Index points to the sentinel? */
  TEST_ASSERT_EQUAL_PTR(list.index, &(list.sentinel));

  /* Sentinel next / prev points to itself? */
  TEST_ASSERT_EQUAL_PTR(list.sentinel.next, &(list.sentinel));
  TEST_ASSERT_EQUAL_PTR(list.sentinel.prev, &(list.sentinel));
}

/* Unity /////////////////////////////////////////////////////// */

void setUp(void) { /* Unity Setup */ }

void tearDown(void) { /* Unity Teardown */ }

int32_t main(void) {
  UNITY_BEGIN();

  RUN_TEST(tc_list_001);

  return UNITY_END();
}