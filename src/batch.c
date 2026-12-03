/* Batch processing: read a CSV of shipments, price each row.
 *
 * Every row is an independent coverage scenario: valid rows, boundary
 * rows, rows that hit business limits and rows with malformed data. */
#include "shipcalc/batch.h"
#include "shipcalc/parser.h"
#include "shipcalc/pricing.h"
#include <string.h>

#define MAX_LINE 512

static void print_quote_row(int line_no, const Shipment *ship,
                            const Quote *q, FILE *out)
{
    if (q->status != QUOTE_OK) {
        fprintf(out, "row %3d: REJECTED  (%s)\n", line_no,
                quote_status_text(q->status));
        return;
    }
    fprintf(out,
            "row %3d: OK  billable %6.2f kg  zone %c  price %8.2f"
            "  (base %7.2f, surcharges %6.2f, discount -%6.2f%s)\n",
            line_no, q->billable_kg, q->zone, q->total, q->base_cost,
            q->surcharges, q->discount,
            ship->express ? ", express" : "");
}

static void print_batch_summary(const BatchStats *stats, FILE *out)
{
    fprintf(out, "---- batch summary ----\n");
    fprintf(out, "rows processed : %d\n", stats->total);
    fprintf(out, "quoted         : %d\n", stats->quoted);
    fprintf(out, "rejected       : %d\n", stats->failed);
    fprintf(out, "skipped        : %d\n", stats->skipped);
}

int run_batch(const char *csv_path, FILE *out, BatchStats *stats)
{
    memset(stats, 0, sizeof(*stats));

    FILE *in = fopen(csv_path, "r");
    if (in == NULL) {
        fprintf(out, "error: cannot open batch file '%s'\n", csv_path);
        return 1;
    }

    char line[MAX_LINE];
    int line_no = 0;
    int any_failed = 0;

    while (fgets(line, sizeof(line), in) != NULL) {
        line_no++;

        /* comments and blank lines are skipped, not counted as data */
        const char *first = line;
        while (*first == ' ' || *first == '\t') {
            first++;
        }
        if (*first == '#' || *first == '\n' || *first == '\r' ||
            *first == '\0') {
            stats->skipped++;
            continue;
        }

        stats->total++;

        Shipment ship;
        char err[128];
        if (parse_csv_shipment(line, &ship, err, sizeof(err)) != 0) {
            fprintf(out, "row %3d: PARSE ERROR  (%s)\n", line_no, err);
            stats->failed++;
            any_failed = 1;
            continue;
        }

        Quote q = calculate_quote(&ship);
        if (q.status != QUOTE_OK) {
            stats->failed++;
            any_failed = 1;
        } else {
            stats->quoted++;
        }
        print_quote_row(line_no, &ship, &q, out);
    }

    fclose(in);
    print_batch_summary(stats, out);
    return any_failed ? 2 : 0;
}
