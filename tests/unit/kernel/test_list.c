/* standard libraries */
#include <stdint.h>
#include <stdio.h>

/* testing framework */
#include "third-party/unity/src/unity.h"

/* libraries to be tested */
#include "kernel/list.h"
#include "third-party/unity/src/unity_internals.h"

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
  /* init an item */
  listitem_t item;
  listitem_init(&item);

  /* unlinked? */
  TEST_ASSERT_NULL(item.container);
}

void tc_list_003(void) {
  /* init a list */
  list_t list;
  list_init(&list);

  /* init an item */
  listitem_t item;
  listitem_init(&item);

  /* insert the item into list */
  list_insertitem_sorted(&list, &item, 1);

  /* has item count been incremented? */
  TEST_ASSERT_EQUAL_INT(1, list.count);

  /* container points towards the list? */
  TEST_ASSERT_EQUAL_PTR(&(list), item.container);
}

void tc_list_004(void) {
  /* init a list */
  list_t list;
  list_init(&list);

  /* init 3 items, A B and C */
  listitem_t itemA, itemB, itemC;
  listitem_init(&itemA);
  listitem_init(&itemB);
  listitem_init(&itemC);

  /* insert out of order with a pair having identical sorting values and another
   * one being larger. New items with identical sorting values as existing items
   * shall be inserted after them. */
  list_insertitem_sorted(&list, &itemC, 2);
  list_insertitem_sorted(&list, &itemA, 1);
  list_insertitem_sorted(&list, &itemB, 1);

  /* check if list is S A B C S */
  TEST_ASSERT_EQUAL_PTR(&itemA, list.sentinel.next);
  TEST_ASSERT_EQUAL_PTR(&itemB, itemA.next);
  TEST_ASSERT_EQUAL_PTR(&itemC, itemB.next);
  TEST_ASSERT_EQUAL_PTR(&list.sentinel, itemC.next);
}

void tc_list_005(void) {
  /* init a list */
  list_t list;
  list_init(&list);

  /* init 4 items, A B and C, then X to be inserted.  */
  listitem_t itemA, itemB, itemC, itemX;
  listitem_init(&itemA);
  listitem_init(&itemB);
  listitem_init(&itemC);
  listitem_init(&itemX);

  /* insert in order with ascending sorting values  */
  list_insertitem_sorted(&list, &itemA, 1);
  list_insertitem_sorted(&list, &itemB, 2);
  list_insertitem_sorted(&list, &itemC, 3);

  /* move the index ourselves to B such that the new item will be
   * inserted behind B */
  list.index = &itemB;

  /* insert new item */
  list_insertitem_roundrobin(&list, &itemX);

  /* check that the index is still B */
  TEST_ASSERT_EQUAL_PTR(&itemB, list.index);

  /* check the order of the whole list is S A X B C S */
  TEST_ASSERT_EQUAL_PTR(&itemA, list.sentinel.next);
  TEST_ASSERT_EQUAL_PTR(&itemX, itemA.next);
  TEST_ASSERT_EQUAL_PTR(&itemB, itemX.next);
  TEST_ASSERT_EQUAL_PTR(&itemC, itemB.next);
  TEST_ASSERT_EQUAL_PTR(&list.sentinel, itemC.next);
}

void tc_list_006(void) {
  /* init a list */
  list_t list;
  list_init(&list);

  /* capture the state of the list after init */
  list_t list_afterinit = list;

  /* init 2 items */
  listitem_t itemA, itemB;
  listitem_init(&itemA);
  listitem_init(&itemB);

  /* insert the item into list */
  list_insertitem_sorted(&list, &itemA, 1);
  list_insertitem_sorted(&list, &itemB, 1);

  /* move the index ourselves to B */
  list.index = &(itemB);

  /* remove B. returning correct (subtracted) new number of items? */
  int32_t numafter = list_removeitem(&(itemB));
  TEST_ASSERT_EQUAL_INT(1, numafter);

  /* no longer referencing previous list? */
  TEST_ASSERT_EQUAL_PTR(NULL, itemB.container);

  /* list index pointing to A? */
  TEST_ASSERT_EQUAL_PTR(list.index, &(itemA));

  /* remove A as well so theres nothing left */
  numafter = list_removeitem(&(itemA));

  /* is the list after removal essentially the fresh list after init? */
  TEST_ASSERT_EQUAL_MEMORY(&list_afterinit, &list, sizeof(list));
}

/* Unity /////////////////////////////////////////////////////// */

void setUp(void) { /* Unity Setup */ }

void tearDown(void) { /* Unity Teardown */ }

int32_t main(void) {
  UNITY_BEGIN();

  RUN_TEST(tc_list_001);
  RUN_TEST(tc_list_002);
  RUN_TEST(tc_list_003);
  RUN_TEST(tc_list_004);
  RUN_TEST(tc_list_005);
  RUN_TEST(tc_list_006);

  return UNITY_END();
}