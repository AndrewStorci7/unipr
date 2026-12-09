#include "settings.h"
#include "util.h"

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

extern const char *program_name;

__attribute__((noreturn, format(printf, 1, 2)))
void fatal(const char *format, ...) {
  va_list ap;

  va_start(ap, format);
  fprintf(stderr, "%s: FATAL: ", program_name);
  vfprintf(stderr, format, ap);
  fprintf(stderr, "\n");
  va_end(ap);
  exit(1);
}

uint32_t random32(uint32_t min, uint32_t max) {
  uint64_t r = (uint64_t) min + rand() / (RAND_MAX / (max - min + 1ULL) + 1ULL);
  assert(r <= UINT32_MAX);
  return (uint32_t) r;
}

uint32_t next_page_reference(void) {
  static uint32_t
    next_page_reference_array[MAX_LOCALITY_SIZE * MAX_REFERENCES_IN_PAGE];
  static uint32_t next_page_reference_array_end = 0;
  static uint32_t next_page_reference_array_index = 0;

  if (next_page_reference_array_index == next_page_reference_array_end) {
    uint32_t locality_size = random32(1, MAX_LOCALITY_SIZE);

    static uint32_t locality_array[MAX_LOCALITY_SIZE];
    for (uint32_t i = 0; i < locality_size; ++i) {
      locality_array[i] = random32(0, NUM_PAGES - 1U);
    }

    next_page_reference_array_index = 0;
    uint32_t page_references
      = locality_size * random32(1, MAX_REFERENCES_IN_PAGE);
    for (uint32_t j = 0; j < page_references; ++j) {
      next_page_reference_array[next_page_reference_array_index++]
        = locality_array[random32(0, MAX_LOCALITY_SIZE - 1U)];
    }
    next_page_reference_array_end = next_page_reference_array_index;
    next_page_reference_array_index = 0;
  }

  assert(next_page_reference_array_index
         < MAX_LOCALITY_SIZE * MAX_REFERENCES_IN_PAGE);
  return next_page_reference_array[next_page_reference_array_index++];
}
