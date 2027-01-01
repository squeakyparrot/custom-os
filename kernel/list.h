
/**
 * @brief Implementation of an an intrusive circular doubly linked list.
 *        This is heavily inspired by FreeRTOS. I have experimented with a few
 *        doubly linked list and found this to be very sensible / implements
 *        the least edge cases handlers.
 */
#ifndef H_KERNEL_LIST_H_
#define H_KERNEL_LIST_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Constants /////////////////////////////////////////////////////// */

/* the sorting value of the sentinel node in the list. For our implementation
 * it is always the biggest amongst all items in the list. */
#define SENTINEL_SORTINGVALUE (INT32_MAX)

/* Structures /////////////////////////////////////////////////////// */

/* forward declare, a list must contain a listitem */
struct list_t;

/**
 * @brief What we call a "Node", but since this is now embedded in TCBs we
 *        simply call it an item in a list
 */
typedef struct listitem_t {
  /* unused for now, used for storing metadata that requires sorting eg wakeup
   * time. */
  int32_t sortingvalue;
  /* pointer to the structure of which this item is embedded inside of,
   * usually a tcb */
  void *owner;
  /* pointer to the list this item belongs to */
  struct list_t *container;
  /* traversal pointers
   * WARNING: pointers ONLY VALID IF ITEM BELONGS TO A LIST CONTAINER. Reading
   * when the item is out of container is UNDEFINED. To check if an item belongs
   * to a container check if (container == NULL) instead. */
  struct listitem_t *prev;
  struct listitem_t *next;

} listitem_t;

typedef struct list_t {
  /* number of listitems in this list*/
  size_t count;
  /* sentinel node. next points to the head, prev points to the tail. Used as
   * a position marker. Always exists. Does not count towards list size.
   * Its value is always the largest of all listitem_ts in the list. */
  listitem_t sentinel;
  /* points to LAST ITEM RETURNED by list_get_owner_of_next_entry, used for list
   * traversal. The ONLY function that increments this is
   * list_get_owner_of_next_entry, which makes index point towards index->next.
   *
   *      index                                                          index
   *        |                      returns C                               |
   *        v                                                              v
   *  A <-> B <-> C   --> list_get_owner_of_next_entry() -->   A <-> B <-> C
   *
   */
  listitem_t *index;
} list_t;

/* Helpers / Wrappers /////////////////////////////////////////////////////// */

static inline void listitem_set_owner(listitem_t *listitem, void *owner) {
  listitem->owner = owner;
}
static inline void listitem_set_container(listitem_t *listitem,
                                          list_t     *container) {
  listitem->container = container;
}
static inline void listitem_set_sortingvalue(listitem_t *listitem,
                                             int32_t     sortingvalue) {
  listitem->sortingvalue = sortingvalue;
}
static inline int32_t listitem_get_sortingvalue(listitem_t *listitem) {
  return listitem->sortingvalue;
}
static inline listitem_t *list_get_head(list_t *list) {
  return (list->sentinel).next;
}
static inline listitem_t *list_get_next(list_t *list) {
  return list->index->next;
}
static inline listitem_t *list_get_owner_of_next_entry(list_t *list) {
  /* TODO fix this, this should skip the sentinel.
   * look at freertos list.h 286
   * this is the only function that advances the index ptr */
  list->index = list->index->next;
  return list->index->owner;
}
static inline listitem_t *list_get_sentinel(list_t *list) {
  return &(list->sentinel);
}
static inline bool    list_isempty(list_t *list) { return (list->count == 0); }
static inline int32_t list_get_length(list_t *list) { return list->count; }

/* Functions /////////////////////////////////////////////////////// */

void    list_init(list_t *list);
void    listitem_init(listitem_t *listitem);
void    list_insertitem_roundrobin(list_t *list, listitem_t *newitem);
void    list_insertitem_sorted(list_t     *list,
                               listitem_t *newitem,
                               int32_t     sortingvalue);
int32_t list_removeitem(listitem_t *removeitem);

#endif /* H_KERNEL_LIST_H_ */