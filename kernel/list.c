
#include "kernel/list.h"

void list_init(list_t *list) {
  /* we start with nothing in the list */
  list->count = 0;
  /* grab a handle to the sentinel */
  listitem_t *sentinel = &(list->sentinel);
  /* set the sentinal value to gigantic such that it always remain at the end
   * of the list. */
  sentinel->sortingvalue = SENTINEL_SORTINGVALUE;
  /* the sentinel node is a marker, it does not technically belong to a list nor
   * a tcb */
  sentinel->owner     = NULL;
  sentinel->container = NULL;
  /* the next and prev pointers of the sentinel points to itself */
  sentinel->prev = &(list->sentinel);
  sentinel->next = &(list->sentinel);
  /* set the traversal pointer to the sentinel marker that always exists in the
   * list. */
  list->index = &(list->sentinel);
}

void listitem_init(listitem_t *listitem) {
  /* ensure the listitem does not belong to any list */
  listitem->container = NULL;
}

/**
 * @brief Inspired by FreeRTOS vListInsertEnd
 */
void list_insertitem_roundrobin(list_t *list, listitem_t *newitem) {
  /*
   *      index                                                   index
   *        |             inserts newitem to                        |
   *        v            the end of the round                       v
   *  A <-> B <-> C   --> list_insertitem() -->   A <-> newitem <-> B <-> C
   *
   * the reason we put it behind B is it is the end of the round. If we put it
   * eg in front of B, recall index points to the node already recalled. Then
   * the next time we call list_get_owner_of_next_entry() that will return
   * newitem instead of C (jumped the queue) which is not what we want.
   */
  /* grab a handle to the index */
  listitem_t *index = list->index;
  /* hook it up */
  newitem->next     = index;
  newitem->prev     = index->prev;
  index->prev->next = newitem;
  index->prev       = newitem;

  /* set container */
  newitem->container = list;

  list->count += 1;
}

/**
 * @brief Inspired by FreeRTOS vListInsert
 *        inserts newitem in the order of item->sortingvalue
 *        unline freertos, we enforce providing a sortingvalue here
 *        to prevent insertion with uninitialised sortingvalues.
 */
void list_insertitem_sorted(list_t     *list,
                            listitem_t *newitem,
                            int32_t     newsortingvalue) {
  listitem_t *iterator;
  listitem_t *sentinel  = &(list->sentinel);
  newitem->sortingvalue = newsortingvalue;

  /* ensure the value of the new item is not as big as the sentinel
   * to not enter an infinite loop */
  if (newsortingvalue == SENTINEL_SORTINGVALUE) {
    /* because the new node must be placed behind the sentinel, we put the
     * iterator one item behind the sentinel */
    iterator = sentinel->prev;
  } else {
    for (iterator = sentinel; iterator->next->sortingvalue <= newsortingvalue;
         iterator = iterator->next) {
      /* run until the iterator is pointing at an item which is smaller or equal
       * to the value we want to insert, and the next item of the iterator is
       * going to be bigger */
    }
  }
  /* insert the new item after the iterator */
  newitem->next       = iterator->next;
  newitem->next->prev = newitem;
  newitem->prev       = iterator;
  iterator->next      = newitem;

  /* set container */
  newitem->container = list;

  list->count += 1;
}

/**
 * @brief Removes an item from its list and returns the new number of items in
 *        the list.
 */
int32_t list_removeitem(listitem_t *removeitem) {
  /* grab a handle to the list containing the item */
  list_t *list = removeitem->container;

  /* stitch the previous and next together */
  removeitem->prev->next = removeitem->next;
  removeitem->next->prev = removeitem->prev;

  /* if the list index is pointing at this, move it back so that
   * when next item is retrieved it will correctly pick up the next item */
  if (list->index == removeitem) {
    list->index = removeitem->prev;
  }

  /* mark the item as not belonging to any list */
  removeitem->container = NULL;

  list->count -= 1;

  return list->count;
}