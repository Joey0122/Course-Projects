#ifndef DLIST_H
#define DLIST_H

class emptyList {
  // OVERVIEW: an exception class
};

template <class T>
class Dlist {
  // OVERVIEW: contains a double-ended, doubly-linked list of objects
 public:
  // Operational methods
  bool isEmpty() const;
  // EFFECTS: returns true if list is empty, false otherwise

  void insertFront(T *op);
  // MODIFIES: this
  // EFFECTS: inserts op at the front of the list

  void insertBack(T *op);
  // MODIFIES: this
  // EFFECTS: inserts op at the back of the list

  T *removeFront();
  // MODIFIES: this
  // EFFECTS: removes and returns first object from non-empty list
  // throws an instance of emptyList if empty

  T *removeBack();
  // MODIFIES: this
  // EFFECTS: removes and returns last object from non-empty list
  // throws an instance of emptyList if empty

  // Maintenance methods
  Dlist();                              // constructor
  Dlist(const Dlist &other);              // copy constructor
  Dlist(Dlist &&other) noexcept;          // move constructor
  Dlist &operator=(const Dlist &other);   // assignment operator
  Dlist &operator=(Dlist &&other) noexcept;  // move assignment operator
  ~Dlist();                              // destructor

 private:
  // A private type
  struct node {
    node *next;
    node *prev;
    T *op;
  };

  node *first{nullptr};  // The pointer to the first node (nullptr if none)
  node *last{nullptr};   // The pointer to the last node (nullptr if none)

  // Utility methods
  void removeAll();
  // MODIFIES: this
  // EFFECTS: called by destructor/operator= to remove and destroy all list
  // elements

  void copyAll(const Dlist &other);
  // MODIFIES: this
  // EFFECTS: called by copy constructor/operator= to copy elements from a
  // source instance l to this instance
};

#include "dlist_impl.h"

#endif
