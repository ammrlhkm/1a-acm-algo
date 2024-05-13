#include <stdio.h>
#include <stdlib.h>

#include "list_edge.h"

list_edge_t list_edge_new() { 
  return NULL; 
}

int list_edge_is_empty(list_edge_t l) {
  return NULL == l;
}

list_edge_t list_edge_add_first(list_edge_t l, edge_t e) {
  list_edge_t p = calloc( 1, sizeof(*p) );
  if( NULL == p) {
    fprintf(stderr, "list_edge_add_first : error allocating list link\n");
    return NULL;
  }
  
  p->val  = e;
  p->next = l;
  return p;
}

size_t list_edge_length(list_edge_t l) {
  size_t len = 0;
  list_edge_t p;
  if(list_edge_is_empty(l)) return 0;
  for( p=l; NULL != p ; p = p->next ) {
    len ++;
  }
  return len;
}

void list_edge_print(list_edge_t l) {
  list_edge_t p;
  printf("\n( ");
  p = l;
  while ( NULL != p ) {
    printf("\t");
    edge_print(p->val);
    printf( "\n" );
    p = p->next;
  }
  printf(")\n");
}

// Precondition : list_edge non vide
edge_t list_edge_first(list_edge_t l){
  assert(!list_edge_is_empty(l));
  return l->val;
}

// Precondition : list_edge non vide
list_edge_t list_edge_next(list_edge_t l){
  assert(!list_edge_is_empty(l));
  return l->next;
}

// Precondition : list_edge non vide
list_edge_t list_edge_del_first(list_edge_t l) {
  if(l == NULL) return l;
  list_edge_t p;
  // Verification de la precondition "liste non vide", avec une assertion
  // assert(!list_edge_is_empty(l));

  p = l->next;
  free(l);
  return p;
}

list_edge_t list_edge_find(list_edge_t l, edge_t e) {
  list_edge_t p;
  for( p=l; ! list_edge_is_empty(p); p=p->next) {
    if(edge_equal(&(p->val), &e)) {
      return p;
    }
  }
  return NULL;
}

list_edge_t list_edge_delete(list_edge_t l) {
  if(list_edge_is_empty(l)) return l;
  list_edge_t p = l;
  int len = list_edge_length(l);
  for(int i = 0; i<len; i++) {
    p = list_edge_del_first(p);
  }
  return p;
}

int list_edge_count(list_edge_t l, edge_t e) { int nb=0;
  list_edge_t p;
  for(p=l; !list_edge_is_empty(p); p=p->next) {
    if(edge_equal(&(p->val), &e)) {
      nb++;
    }
  }
  return nb;
}

list_edge_t list_edge_add_last(list_edge_t l, edge_t e) {
  if(list_edge_is_empty(l)) {
    l = list_edge_add_first(l, e);
    return l;
  }
  
  list_edge_t p;
  for(p=l; NULL!=p->next; p=p->next);
  list_edge_t new = calloc(1, sizeof(*new));
  if (NULL==new) {
    fprintf( stderr, "Fatal: Unable to allocate new list_edge link.\n" );
    return l;
  }
  p->next = new;
  new->val  = e;
  new->next = NULL;
  return l;
}

list_edge_t list_edge_concat(list_edge_t l1, list_edge_t l2) {
  list_edge_t p = l1, c = p;
  if(list_edge_is_empty(l1)) return l2;
  for(p = l1; NULL!=p->next; p = p->next);
  p->next = l2;
  return c;
}

list_edge_t list_edge_copy(list_edge_t l) { 
  list_edge_t copy = NULL;
  list_edge_t p = NULL;
  while(NULL!=l) {
    if(list_edge_is_empty(copy)) {
      copy = list_edge_add_first(copy, l->val);
      p = copy;
    }
    else {
      p->next = calloc(1, sizeof(*p));
      p = p->next;
      p->val = l->val;
      p->next = NULL;
    }
    l = l->next;
  }
  return copy;
}

list_edge_t orderedlist_edge_add(list_edge_t l, edge_t e) {
  if(list_edge_is_empty(l) || e.cost<l->val.cost) l = list_edge_add_first(l, e);
  else {
    list_edge_t p = l;
    while(NULL!=p->next) {
      if(edge_compare(&e, &(p->next->val))<=0) {
        p->next = list_edge_add_first(p->next, e);
        return l;
      }
      p = p->next;
    }
    l=list_edge_add_last(l, e);
  }
  return l;
}

list_edge_t list_edge_remove_n(list_edge_t l, int n) {
  // 1st case : if list is empty
  if(list_edge_is_empty(l)) return l;

  // 2nd case : if n is the first element
  list_edge_t p = l;
  if(1==n) {
    l = l->next;
    free(p);
    return l;
  }

  // 3rd case : if n is not the first element
  do {
    n--;
    if(1==n) {
      list_edge_t rem = p->next;
      p->next = rem->next;
      free(rem);
      return l;
    }
    p = p->next;
  } while(NULL!=p->next);

  // 4th case : n is superior than list's size
  fprintf(stderr, "[ERROR]\tn is superior than list's size.\n");
  return l;
}

list_edge_t list_edge_sort(list_edge_t l) {
  list_edge_t lsorted = list_edge_new();
  for(edge_t e; !list_edge_is_empty(l); l = list_edge_del_first(l)) {
    e = l->val;
    lsorted = orderedlist_edge_add(lsorted, e);
  }
  return lsorted;
}

int list_edge_total_cost(list_edge_t l) {
  int totalCost = 0;
  while(!list_edge_is_empty(l)) {
    totalCost += l->val.cost;
    l = l->next;
  }
  return totalCost;
}
list_edge_t get_middle(list_edge_t l){
  if(l==NULL || l->next==NULL) return l;
  list_edge_t middle=l;
  list_edge_t end=l->next;
  while(end!=NULL && end->next!=NULL){
    middle=end;
    end=end->next->next;
  }
  return middle;
}
list_edge_t merge(list_edge_t l1,list_edge_t l2){
  if (l1==NULL) return l2;
  if (l2==NULL) return l1;
  list_edge_t res=NULL;
  list_edge_t last=NULL;
  while( l1!=NULL && l2!=NULL){
   if (l1->val.cost<l2->val.cost){
      if (res==NULL){
        res=l1;
        last=l1;
      }
      else{
        last->next=l1;
        last=last->next;
      }
  l1=l1->next;
  }
  else{
    if (res==NULL){
      res=l2;
      last=l2;
    }
    else{
      last->next=l2;
      last=last->next;
    }
    l2=l2->next;
  }
  
  }
  if(l1!=NULL) {
    last->next=l1;
  }
  else {
    last->next=l2;
  }
  return res;
}
list_edge_t merge_sort(list_edge_t l){
  if(l==NULL|| l->next==NULL) return l;
  list_edge_t middle=get_middle(l);
  list_edge_t nexttomiddle=middle->next;
  middle->next=NULL;
  list_edge_t left=merge_sort(l);
  list_edge_t right=merge_sort(nexttomiddle);

  return merge(left,right);
}