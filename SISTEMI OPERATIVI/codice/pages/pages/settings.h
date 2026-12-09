#ifndef settings_h
#define settings_h 1

#ifndef VERBOSE
#define VERBOSE 0
#endif

#include <assert.h>
#include <stdint.h>

#ifndef NUM_REFERENCES_IN_QUANTUM
#define NUM_REFERENCES_IN_QUANTUM 1000U
#endif

#ifndef NUM_FRAMES
#define NUM_FRAMES 128U
#endif

#ifndef NUM_PAGES
#define NUM_PAGES 2048U
#endif

#ifndef PAGE_SIZE
#define PAGE_SIZE 4096U
#endif

#ifndef MAX_LOCALITY_SIZE
#define MAX_LOCALITY_SIZE (NUM_FRAMES/2U)
#endif

#ifndef MAX_REFERENCES_IN_PAGE
#define MAX_REFERENCES_IN_PAGE (PAGE_SIZE/8U)
#endif

static_assert(NUM_FRAMES <= NUM_PAGES,
              "NUM_FRAMES must be less than or equal NUM_PAGES");

static_assert(UINT32_MAX >= NUM_PAGES,
              "NUM_PAGES is too large for uint32_t");

#endif // ifndef settings_h
