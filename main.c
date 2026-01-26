#include <assert.h>
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "deq.h"

// Helper to stringify data for printing
char *dataToStr(Data d) {
  char *s;
  if (asprintf(&s, "%s", (char *)d) == -1)
    return NULL;
  return s;
}

// Helper for map test
void printData(Data d) {
  printf("Map Item: %s\n", (char*)d);
}

void test_basic() {
  printf("Test: Basic Put/Get\n");
  Deq q = deq_new();
  assert(deq_len(q) == 0);

  deq_head_put(q, "A");
  deq_tail_put(q, "B");
  deq_head_put(q, "C"); // C A B

  assert(deq_len(q) == 3);
  char *s = deq_str(q, 0);
  printf("State: %s\n", s);
  assert(strcmp(s, "C A B") == 0);
  free(s);

  assert(strcmp((char *)deq_head_get(q), "C") == 0);
  assert(strcmp((char *)deq_tail_get(q), "B") == 0);
  assert(strcmp((char *)deq_tail_get(q), "A") == 0);
  assert(deq_len(q) == 0);

  deq_del(q, 0);
}

void test_ith() {
  printf("Test: ith\n");
  Deq q = deq_new();
  deq_tail_put(q, "0");
  deq_tail_put(q, "1");
  deq_tail_put(q, "2");
  // 0 1 2

  assert(strcmp((char *)deq_head_ith(q, 0), "0") == 0);
  assert(strcmp((char *)deq_head_ith(q, 1), "1") == 0);
  assert(strcmp((char *)deq_head_ith(q, 2), "2") == 0);

  assert(strcmp((char *)deq_tail_ith(q, 0), "2") == 0);
  assert(strcmp((char *)deq_tail_ith(q, 1), "1") == 0);
  assert(strcmp((char *)deq_tail_ith(q, 2), "0") == 0);

  deq_del(q, 0);
}

void test_rem() {
  printf("Test: rem\n");
  Deq q = deq_new();
  char *d1 = "D1";
  char *d2 = "D2";
  char *d3 = "D3";

  deq_tail_put(q, d1);
  deq_tail_put(q, d2);
  deq_tail_put(q, d3);
  // D1 D2 D3

  // Remove middle (search from head)
  assert(deq_head_rem(q, d2) == d2);
  assert(deq_len(q) == 2);
  // D1 D3

  // Remove non-existent
  assert(deq_head_rem(q, "NonExistent") == 0);
  assert(deq_len(q) == 2);

  // Remove head (search from tail)
  assert(deq_tail_rem(q, d1) == d1);
  assert(deq_len(q) == 1);
  // D3

  // Remove remaining
  assert(deq_tail_rem(q, d3) == d3);
  assert(deq_len(q) == 0);
  
  // Test removing from empty (should return 0, not crash)
  assert(deq_head_rem(q, d1) == 0);

  deq_del(q, 0);
}

void test_map() {
  printf("Test: map\n");
  Deq q = deq_new();
  deq_tail_put(q, "One");
  deq_tail_put(q, "Two");
  
  // Visually inspect output: should print "One" then "Two"
  deq_map(q, printData);
  
  deq_del(q, 0);
}

int main() {
  test_basic();
  test_ith();
  test_rem();
  test_map();
  printf("All tests passed!\n");
  return 0;
}