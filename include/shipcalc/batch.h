#ifndef SHIPCALC_BATCH_H
#define SHIPCALC_BATCH_H

#include <stdio.h>

/* Summary counters for one batch run. */
typedef struct {
    int total;    /* data rows found                     */
    int quoted;   /* rows priced successfully            */
    int failed;   /* rows rejected (bad data or limits)  */
    int skipped;  /* comments and empty lines            */
} BatchStats;

/* Process a CSV batch file, printing one line per row and a summary.
 * Returns 0 when every data row was priced, 2 when any row failed,
 * and 1 when the file itself could not be read. */
int run_batch(const char *csv_path, FILE *out, BatchStats *stats);

#endif /* SHIPCALC_BATCH_H */
