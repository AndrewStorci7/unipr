#include "util.h"
#include "pra.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

const char* program_name;

__attribute__((noreturn))
void usage(void) {
  fprintf(stderr, "usage: %s N, where 0 <= N < %u\n",
          program_name, UINT32_MAX);
  exit(1);
}

int main(int argc, char *argv[]) {
  program_name = argv[0];

  if (argc != 2) {
    usage();
  }

  char* endptr;
  long N = strtol(argv[1], &endptr, 10);
  if (*endptr != '\0' || N < 0 || N >= UINT32_MAX) {
    usage();
  }

  uint32_t num_refs = N;

  pra_initialize(num_refs);

  for (uint32_t num_ref = 0; num_ref < num_refs; ++num_ref) {
    pra_reference(next_page_reference());
  }

  printf("page_faults = %u\n", pra_page_faults());
}
