/*
 * Homework 10
 * Zubin Sidhu
 * CS 240, Spring 2025
 * Purdue University
 */

#include "hw10.h"

#include <assert.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>

/*
 * Insert Child - Helper function that given a parent and child, inserts
 * the child into the parent's children list based on birth year such that
 * the head of the list is the oldest
 */

void insert_child(person_t *father_ptr, person_t *mother_ptr, person_t *ch_ptr) {
  person_t *parent = father_ptr;
  person_t *mother = mother_ptr;
  person_t *child = ch_ptr;
  if (parent == NULL && mother != NULL) {
    parent = mother;
  }
  else if (parent == NULL && mother == NULL) {
    return;
  }

  person_t *prev = NULL;
  person_t *curr = parent->first_child;
  while ((curr != NULL) && (curr->birth_year < child->birth_year)) {
    prev = curr;
    curr = curr->next_sibling;
  }

  /* Check if this is the first child, if so, adjust ptrs for both parents */

  if (curr == parent->first_child) {
    parent->first_child = child;
    if (mother != NULL) {
      mother->first_child = child;
    }
  }
  else {
    prev->next_sibling = child;
  }

  child->next_sibling = curr;
} /* insert_child() */

void print_children(person_t *person) {
  if (person == NULL) {
    printf("DEBUG::Person has no kids\n");
    return;
  }
  person_t *child = person->first_child;
  while (child != NULL) {
    printf("DEBUG::%s\n", child->name);
    child = child->next_sibling;
  }
}

/*
 * Create Person - Creates a new person using the input parameters and inserts
 * the person into both parent's family trees
 */

person_t *create_person(char *name, int birth_year, person_t *father,
                        person_t *mother) {
  assert(name != NULL);
  assert(birth_year >= 0);

  person_t *new_person = (person_t *)malloc(sizeof(person_t));
  assert(new_person != NULL);

  char *copy = (char *)malloc(strlen(name) + 1);
  assert(copy != NULL);
  strcpy(copy, name);

  new_person->name = copy;
  new_person->birth_year = birth_year;
  new_person->father = father;
  new_person->mother = mother;
  new_person->first_child = NULL;
  new_person->next_sibling = NULL;

  insert_child(father, mother, new_person);

  return new_person;
} /* create_person() */

/*
 * Get Parent - Returns the parent of the input parameter person or NULL
 * if none exist
 */

person_t *get_parent(person_t *person, enum parent ptype) {
  assert(person != NULL);
  assert(ptype == MOTHER || ptype == FATHER);

  return (ptype == MOTHER) ? person->mother : person->father;
} /* get_parent() */

/*
 * Is Ancestor - Checks if the first parameter person is the ancestor of the
 * second person by checking both the mother and father of the person being
 * checked and recursively checking the parents to the ancestor
 */

person_t *is_ancestor(person_t *person_1, person_t *person_2) {
  if (person_1 == NULL || person_2 == NULL) {
    return NULL;
  }
  //printf("DEBUG::Comparing %s to %s\n", person_1->name, person_2->name);
  if (person_2 == person_1) {
    //printf("DEBUG::Match Found: %s\n", person_2->name);
    return person_2;
  }

  person_t *temp = is_ancestor(person_1, person_2->mother);
  if (temp != NULL) {
    return temp;
  }
  temp = is_ancestor(person_1, person_2->father);
  if (temp != NULL) {
    return temp;
  }
  temp = is_ancestor(person_1->mother, person_2);
  if (temp != NULL) {
    return temp;
  }
  temp = is_ancestor(person_1->father, person_2);
  if (temp != NULL) {
    return temp;
  }

  return NULL;
} /* is_ancestor() */

/*
 * Get Common Ancestor - Finds the closest common ancestor between two
 * parameter people by comparing both people's parents until a match is found
 * and returns NULL if no common ancestor
 */

person_t *get_common_ancestor(person_t *person_1, person_t *person_2) {
  assert(person_1 != NULL);
  assert(person_2 != NULL);

  return is_ancestor(person_1, person_2);
} /* get_common_ancestor() */

/*
 * Print Ancestry Helper - Allows the print ancestry function to recursively
 * print out ancestors in a properly structured list
 */

void print_ancestry_helper(person_t *person, int depth, int depth_limit) {
  assert(person);
  if ((!person) || ((depth_limit != 1) && (depth > depth_limit))) {
    return;
  }
  for (int i = 1; i < depth; ++i) {
    printf("|  ");
  }
  if (depth != 0) {
    printf("|- %s\n", person->name);
  }
  else {
    printf("%s\n", person->name);
  }

  if (depth_limit == depth) {
    return;
  }
  if (person->mother != NULL) {
    print_ancestry_helper(person->mother, depth + 1, depth_limit);
  }
  if (person->father != NULL) {
    print_ancestry_helper(person->father, depth + 1, depth_limit);
  }
} /* print_ancestry_helper() */

/*
 * Print Ancestry - Recursively prints a person's ancestry tree up to the
 * given depth limit provided by the second argument. If a depth limit is -1
 * then the whole ancestor tree is printed. Each ancestor is displayed
 * hierarchally, with indentation representing generational depth. The first
 * level displays the person's name, followed by their parents, grandparents,
 * and so on
 */

void print_ancestry(person_t *person, int depth_limit) {
  assert(person);
  assert(depth_limit >= -1);
  if (depth_limit == -1) {
    depth_limit = 100;
  }
  print_ancestry_helper(person, 0, depth_limit);
} /* print_ancestry() */

/*
 * Print Descendants Helper - Assists Print Descendants with recursively
 * printing out the descendant tree in a properly formatted tree
 */

void print_descendants_helper(person_t *person, int depth, int depth_limit) {
  if ((!person) || ((depth_limit != -1) && (depth > depth_limit))) {
    return;
  }
  for (int i = 1; i < depth; ++i) {
    printf("|  ");
  }
  if (depth != 0) {
    printf("|- %s\n", person->name);
  }
  else {
    printf("%s\n", person->name);
  }

  if (depth_limit == depth) {
    return;
  }
  for(person_t *child = person->first_child; child; child = child->next_sibling) {
    print_descendants_helper(child, depth + 1, depth_limit);
  }
} /* print_descendants_helper() */

/*
 * Print Descendants - Recursively prints a person's line of descendants
 * up to given depth limit provided by the second argument. If a depth limit is
 * -1 then the whole descendant tree is printed. Each ancestor is displayed
 * hierarchally, with indentation representing generational depth. The first
 * level displays the person's name, followed by their children, their children
 * and so on
 */

void print_descendants(person_t *person, int depth_limit) {
  assert(person);
  assert(depth_limit >= -1);
  if (depth_limit == -1) {
    depth_limit = 100;
  }
  print_descendants_helper(person, 0, depth_limit);
} /* print_descendants() */

/*
 * Find Oldest Ancestor - Recursively searches through the ancestral tree of
 * the person and compares the age of both the mother and father recursively
 * until it reaches the oldest mother and father and compares them to see who
 * is older or has the name that comes first in the tree and returns that
 * person
 */

person_t *find_oldest_ancestor(person_t *person) {
  assert(person != NULL);
  //printf("DEBUG::Evaluate person = %s, year = %d\n", person->name, person->birth_year);
  if (person->father == NULL && person->mother == NULL) {
    return NULL;
  }

  person_t *oldest_mother = NULL;
  person_t *oldest_father = NULL;

  if (person->mother != NULL) {
    oldest_mother = find_oldest_ancestor(person->mother);
  }
  if (person->father != NULL) {
    oldest_father = find_oldest_ancestor(person->father);
  }
  person_t *oldest = NULL;

  if (oldest_mother == NULL) {
    oldest_mother = person->mother;
  }
  if (oldest_father == NULL) {
    oldest_father = person->father;
  }

  if (oldest_mother == NULL && oldest_father != NULL) {
    oldest = oldest_father;
  }
  if (oldest_mother != NULL && oldest_father == NULL) {
    oldest = oldest_mother;
  }

  if (((oldest_mother->birth_year) < (oldest_father->birth_year)) ||
      (((oldest_mother->birth_year) == (oldest_father->birth_year)) &&
      (strcmp(oldest_mother->name, oldest_father->name) < 0))) {
    oldest = oldest_mother;
  }

  if (((oldest_father->birth_year) < (oldest_mother->birth_year)) ||
      (((oldest_father->birth_year) == (oldest_mother->birth_year)) &&
      (strcmp(oldest_father->name, oldest_mother->name) < 0))) {
    oldest = oldest_father;
  }

  if (oldest == NULL) {
    return person;
  }

  //printf("DEBUG::Returning oldest = %s, year = %d\n", oldest->name, oldest->birth_year);
  return oldest;
} /* find_oldest_ancestor() */

/*
 * Get Cousins - Returns a dynamically allocated array of pointers to all of
 * the inputed person's cousins (a cousin is defined as the child of the
 * person's parent's siblings). The array stores cousins in increasing order
 * by birth year and ties are broken by increasing lexicographical order
 */

person_t **get_cousins(person_t *person, int *count) {
  assert(person);
  assert(count);
  *count = 0;

  person_t **arr = NULL;

  for (int i = 0; i < 2; i++) {
    person_t *parent = (i == 0) ? person->mother : person->father;
    if (!parent) {
      continue;
    }

    person_t *grandparent = parent->mother ? parent->mother : parent->father;
    if (!grandparent) {
      continue;
    }

    for (person_t *sibling = grandparent->first_child; sibling != NULL;
         sibling = sibling->next_sibling) {
      if (sibling == parent) {
        continue;
      }

      for (person_t *child = sibling->first_child; child != NULL;
           child = child->next_sibling) {
        //(*count)++;

        if (arr == NULL) {
          arr = malloc(sizeof(person_t *));
          assert(arr != NULL);
        }
        else {
          arr = realloc(arr, ((*count) + 1) * sizeof(person_t *));
        }

        int insert_index = *count;
        while (insert_index > 0) {
          person_t *prev = arr[insert_index - 1];

          int cmp = 0;
          if ((child->birth_year) != (prev->birth_year)) {
            cmp = child->birth_year - prev->birth_year;
          }
          else {
            cmp = strcmp(child->name, prev->name);
          }

          if (cmp >= 0) {
            break;
          }

          arr[insert_index] = arr[insert_index - 1];
          insert_index--;
        }

        arr[insert_index] = child;
        (*count)++;
      }
    }
  }

  return arr;
} /* get_cousins() */

/* Nullify Children - Helper Function */

void nullify_children(person_t *person) {
  if (person == NULL) {
    return;
  }
  if (person->first_child == NULL) {
    return;
  }
  for (person_t *child = person->first_child; child; child = child->next_sibling) {
    printf("DEBUG::Nullifying Child: %s of parent %s\n", child->name, person->name);
    if (child->mother == person) {
      child->mother = NULL;
    }
    if (child->father == person) {
      child->father = NULL;
    }
  }
  person->first_child = NULL;
} /* nullify_children() */

/*
 * Delete Tree - Deletes the entire tree given by the parameter and all
 * associated data recursively. After deletion, the pointer to the root of the
 * tree given by the parameter is set to NULL
 */

void delete_tree(person_t **root) {
  assert(root);
  assert(*root);
  person_t *person = *root;

  printf("DEBUG::Processing:  %s\n", person->name);

  /* First null the pointers for the person's children */

  nullify_children(person);

  /* Store person's parent information */

  person_t *father = person->father;
  person_t *mother = person->mother;
  person_t *first_child = NULL;

  /* If this is the ancestor with no parents, delete it and exit */ 

  if (father == NULL && mother == NULL) {
    printf("DEBUG::Freeing person: %s, bytes: %ld + %ld\n",
            person->name, (sizeof(char) * (strlen(person->name) + 1)), sizeof(person_t));

    if (person->next_sibling != NULL) {
      printf("DEBUG::Process Parentless Sibling: %s\n", person->next_sibling->name);
      delete_tree(&(person->next_sibling));
    }

    free(person->name);
    free(person);
  }

  /* Grab first child of parents and delete siblings including person */

  if (father != NULL) {
    first_child = father->first_child;
  }
  else if (mother != NULL) {
    first_child = mother->first_child;
  }

  nullify_children(father);
  nullify_children(mother);

  person_t *sibling = first_child;
  while (sibling != NULL) {
    nullify_children(sibling);
    person_t *temp = sibling;
    sibling = sibling->next_sibling;
    printf("DEBUG::Freeing sibling: %s, bytes: %ld + %ld\n",
            temp->name, (sizeof(char) * (strlen(temp->name) + 1)), sizeof(person_t));
    free(temp->name);
    free(temp);
  }

  if (mother != NULL) {
    printf("DEBUG::Process Mother: %s\n", mother->name);
    delete_tree(&mother);
  }

  if (father != NULL) {
    printf("DEBUG::Process Father: %s\n", father->name);
    delete_tree(&father);
  }

  *root = NULL;
} /* delete_tree() */
