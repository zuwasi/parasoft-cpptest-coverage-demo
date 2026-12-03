#ifndef SHIPCALC_PARSER_H
#define SHIPCALC_PARSER_H

#include <stddef.h>
#include "shipcalc/pricing.h"

/* Parse a strictly-formatted decimal number ("1", "2.5", "-3.0").
 * Rejects empty strings, trailing junk and overflow.
 * Returns 0 on success, nonzero on failure. */
int parse_double_strict(const char *text, double *out);

/* Parse an integer ("0", "1"). Returns 0 on success, nonzero on failure. */
int parse_int_strict(const char *text, int *out);

/* Parse 'calc' command arguments:
 *   argv[0] = weight, argv[1] = distance, then optional options:
 *     --express
 *     --fragile
 *     --insurance=<value>
 * On failure, writes a human readable reason into err.
 * Returns 0 on success, nonzero on failure. */
int parse_shipment_args(int argc, char **argv, Shipment *out,
                        char *err, size_t err_size);

/* Parse one CSV row for 'batch' mode:
 *   weight,distance,length,width,height,express,fragile,insured_value
 * Lines starting with '#' and empty lines are skipped by the caller.
 * On failure, writes a human readable reason into err.
 * Returns 0 on success, nonzero on failure. */
int parse_csv_shipment(const char *line, Shipment *out,
                       char *err, size_t err_size);

#endif /* SHIPCALC_PARSER_H */
