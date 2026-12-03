/* shipcalc: a small shipping cost calculator used as the coverage demo
 * project for Parasoft C/C++test application coverage.
 *
 * Usage:
 *   shipcalc calc <weight_kg> <distance_km> [--express] [--fragile]
 *                 [--insurance=<value>] [--dims=LxWxH]
 *   shipcalc batch <file.csv>
 *   shipcalc rates
 *   shipcalc help | version
 */
#include "shipcalc/pricing.h"
#include "shipcalc/parser.h"
#include "shipcalc/batch.h"
#include <stdio.h>
#include <string.h>

#define SHIPCALC_VERSION "1.0.0"

static void print_usage(void)
{
    printf("shipcalc %s: shipping cost calculator\n", SHIPCALC_VERSION);
    printf("\n");
    printf("usage:\n");
    printf("  shipcalc calc <weight_kg> <distance_km> [options]\n");
    printf("      options: --express --fragile --insurance=<value>\n");
    printf("               --dims=LxWxH  (cm, for volumetric weight)\n");
    printf("  shipcalc batch <file.csv>\n");
    printf("      CSV columns:\n");
    printf("      weight,distance,length,width,height,express,fragile,insured_value\n");
    printf("  shipcalc rates\n");
    printf("  shipcalc help\n");
    printf("  shipcalc version\n");
}

static void print_quote(const Shipment *ship, const Quote *q)
{
    printf("billable weight : %8.2f kg\n", q->billable_kg);
    printf("distance zone   : %c\n", q->zone);
    printf("base cost       : %8.2f\n", q->base_cost);
    printf("surcharges      : %8.2f\n", q->surcharges);
    printf("volume discount : -%7.2f\n", q->discount);
    printf("TOTAL           : %8.2f\n", q->total);
    (void)ship;
}

static int cmd_calc(int argc, char **argv)
{
    Shipment ship;
    char err[128];
    if (parse_shipment_args(argc - 2, argv + 2, &ship, err, sizeof(err)) != 0) {
        fprintf(stderr, "error: %s\n", err);
        fprintf(stderr, "usage: shipcalc calc <weight_kg> <distance_km> [options]\n");
        return 1;
    }

    Quote q = calculate_quote(&ship);
    if (q.status != QUOTE_OK) {
        fprintf(stderr, "error: %s\n", quote_status_text(q.status));
        return 2;
    }
    print_quote(&ship, &q);
    return 0;
}

static int cmd_batch(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "error: missing batch file path\n");
        fprintf(stderr, "usage: shipcalc batch <file.csv>\n");
        return 1;
    }
    BatchStats stats;
    return run_batch(argv[2], stdout, &stats);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        print_usage();
        return 1;
    }

    const char *cmd = argv[1];
    if (strcmp(cmd, "calc") == 0) {
        return cmd_calc(argc, argv);
    }
    if (strcmp(cmd, "batch") == 0) {
        return cmd_batch(argc, argv);
    }
    if (strcmp(cmd, "rates") == 0) {
        print_rates();
        return 0;
    }
    if (strcmp(cmd, "version") == 0) {
        printf("shipcalc %s\n", SHIPCALC_VERSION);
        return 0;
    }
    if (strcmp(cmd, "help") == 0) {
        print_usage();
        return 0;
    }

    fprintf(stderr, "error: unknown command '%s'\n", cmd);
    print_usage();
    return 1;
}
