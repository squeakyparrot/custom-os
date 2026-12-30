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
  TEST_ASSERT_EQUAL_PTR(&(list.sentinel), list.index);

  /* Sentinel next / prev points to itself? */
  TEST_ASSERT_EQUAL_PTR(&(list.sentinel), list.sentinel.next);
  TEST_ASSERT_EQUAL_PTR(&(list.sentinel), list.sentinel.prev);
}

void tc_list_002(void) {
  /* init a list */
  list_t list;
  list_init(&list);

  /* init an item */
  listitem_t listitem;
  listitem_init(&listitem);

  /* next / prev points to nothing? */
  TEST_ASSERT_NULL(listitem.next);
  TEST_ASSERT_NULL(listitem.prev);

  /* insert the item into list */
  list_inseritem_sorted(&list, &listitem);

  /* has item count been incremented? */
  TEST_ASSERT_EQUAL_INT(1, list.count);

  /* container points towards the list? */
  TEST_ASSERT_EQUAL_PTR(&(list), listitem.container);
}

/* Unity /////////////////////////////////////////////////////// */

void setUp(void) { /* Unity Setup */ }

void tearDown(void) { /* Unity Teardown */ }

int32_t main(void) {
  UNITY_BEGIN();

  RUN_TEST(tc_list_001);

  return UNITY_END();
}