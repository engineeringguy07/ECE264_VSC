#include "filetree.h"
#include "helpers.h"
#include <stdlib.h>

/*
 * Implement the THREE functions marked TODO in this file.
 *
 * All string parsing and linked-list work is already done for you in
 * helpers.c. Read helpers.h first. The helpers you will need:
 *
 *   void get_first_name(const char *path, char *out);  first name of a path
 *   const char *get_rest_path(const char *path);       path without first name
 *   bool is_empty_path(const char *path);              is the path ""?
 *
 *   Node *create_node(const char *name);               allocate a new node
 *   Node *find_child(const Node *dir, const char *name);  look up a child
 *   void append_child(Node *dir, Node *child);         attach at end of list
 *   void remove_child(Node *dir, Node *child);         detach (does not free)
 *
 * Loops (for, while) ARE allowed in this assignment.
 */

/* ========================================================================= */
/* Part 1: Adding Files and Folders                                          */
/* ========================================================================= */

/**
 * TODO: Add the file or folder at path. path starts from the folder dir.
 *
 * Returns 1 if the LAST name in path was newly created.
 * Returns 0 if it already existed (the tree must not change).
 *
 * Requirements & Hints:
 * 1. Split the path into its first name and the rest:
 *      char name[MAX_NAME_LEN + 1];
 *      get_first_name(path, name);
 *      const char *rest = get_rest_path(path);
 * 2. Look for name among dir's children with find_child().
 * 3. If it is NOT there:
 *      - Create it with create_node(name). (If create_node returns NULL,
 *        return 0.)
 *      - Attach it to dir with append_child().
 *      - Remember that you created it.
 *    Missing folders in the middle of a path are created the same way.
 * 4. Base case: If rest is empty (is_empty_path), name was the last name
 *    in the path. Return 1 if you created it in step 3, otherwise 0.
 * 5. Recursive step: go one level down the tree with the rest of the path:
 *      return addPath(child, rest);
 *
 * Example: on an empty tree, addPath(root, "/docs/hw.c") creates folder
 * "docs" under the root, then file "hw.c" under "docs", and returns 1.
 */
int addPath(Node *dir, const char *path) {
  /* YOUR IMPLEMENTATION HERE */
  char name[MAX_NAME_LEN + 1];
  get_first_name(path, name);
  const char *rest = get_rest_path(path);
  Node *child = find_child(dir, name);
  bool created = false;
  if (child == NULL) 
  {
    child = create_node(name);
    if (child == NULL) {
      return 0;
    }
    append_child(dir, child);
    created = true;
  }
  if (is_empty_path(rest)) {
    return created ? 1 : 0; // base case
  }
  return addPath(child, rest); //recursive step
}

/* ========================================================================= */
/* Part 2: Deleting Files and Folders                                        */
/* ========================================================================= */


/**
 * TODO: Delete the file or folder at path. path starts from the folder dir.
 *
 * Returns the number of FILES deleted (folders are not counted).
 * Returns 0 if path does not exist (the tree must not change).
 *
 * Requirements & Hints:
 * 1. Split the path into name and rest, exactly as in addPath().
 * 2. Look for name among dir's children with find_child().
 *    If it is not there, the path does not exist: return 0.
 * 3. Recursive step: If rest is NOT empty, go one level down:
 *      return deletePath(child, rest);
 * 4. Base case: If rest is empty, child is the node to delete:
 *      - First detach it from dir with remove_child().
 *      - Then free it with free_subtree() and return the result.
 *    The order matters: detach first, free second.
 */
int deletePath(Node *dir, const char *path) {
  /* YOUR IMPLEMENTATION HERE */
  char name[MAX_NAME_LEN + 1];
  get_first_name(path, name);
  const char *rest = get_rest_path(path);
  Node *child = find_child(dir, name);
  if (child == NULL) {
    return 0; // path does not exist
  }
  if (is_empty_path(rest)) {
    remove_child(dir, child); //detach 
    return free_subtree(child); // free node and return number of files freed
  }
  return deletePath(child, rest); // recursive step
}

/**
 * TODO: Free node and everything below it.
 *
 * Returns the number of FILES that were freed. Folders are NOT counted,
 * so freeing an empty folder returns 0.
 *
 * Requirements & Hints:
 * 1. Base case: If node is NULL, return 0.
 * 2. Start a count: 1 if node is a file (node->is_file), 0 if it is a folder.
 * 3. Recursive step: for each child of node (start at node->first_child and
 *    move along next_sibling), add free_subtree(child) to the count.
 *    IMPORTANT: save child->next_sibling in a variable BEFORE the recursive
 *    call. After the call, child has been freed and must not be read.
 * 4. Free node->name, then free node itself. (create_node allocated both.)
 * 5. Return the count.
 *
 * Note: destroyTree() in helpers.c calls this function on the root, so every
 * test needs it to finish without memory leaks.
 */
int free_subtree(Node *node) {
  /* YOUR IMPLEMENTATION HERE */
  if (node == NULL) // base case
  {
    return 0;
  }
  int count = node->is_file ? 1 : 0;
  Node *child = node->first_child;
  while (child != NULL) // recursive step
  {
    Node *next_sibling = child->next_sibling; // IMPORTANT
    count += free_subtree(child);
    child = next_sibling;
  }
  free(node->name);
  free(node);
  return count;
}