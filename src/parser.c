/* Argument and CSV parsing for shipcalc.
 *
 * Strict parsing with full validation, so error paths are easy to
 * exercise from the CLI for the coverage demo. */
#include "shipcalc/parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

static const char *skip_ws(const char *s)
{
    while (*s == ' ' || *s == '\t') {
        s++;
    }
    return s;
}

int parse_double_strict(const char *text, double *out)
{
    char *end = NULL;
    const char *start = skip_ws(text);
    if (*start == '\0') {
        return -1;
    }
    errno = 0;
    double value = strtod(start, &end);
    if (end == start || errno == ERANGE) {
        return -1;
    }
    end = (char *)skip_ws(end);
    if (*end != '\0') {
        return -1; /* trailing junk after the number */
    }
    *out = value;
    return 0;
}

int parse_int_strict(const char *text, int *out)
{
    char *end = NULL;
    const char *start = skip_ws(text);
    if (*start == '\0') {
        return -1;
    }
    errno = 0;
    long value = strtol(start, &end, 10);
    if (end == start || errno == ERANGE) {
        return -1;
    }
    end = (char *)skip_ws(end);
    if (*end != '\0') {
        return -1;
    }
    *out = (int)value;
    return 0;
}

static void set_err(char *err, size_t err_size, const char *fmt, const char *what)
{
    if (err != NULL && err_size > 0) {
        snprintf(err, err_size, fmt, what != NULL ? what : "");
    }
}

static int apply_option(Shipment *out, const char *arg,
                        char *err, size_t err_size)
{
    if (strcmp(arg, "--express") == 0) {
        out->express = 1;
        return 0;
    }
    if (strcmp(arg, "--fragile") == 0) {
        out->fragile = 1;
        return 0;
    }
    if (strncmp(arg, "--insurance=", 12) == 0) {
        double value = 0.0;
        if (parse_double_strict(arg + 12, &value) != 0) {
            set_err(err, err_size, "bad insurance value: '%s'", arg + 12);
            return -1;
        }
        out->insured_value = value;
        return 0;
    }
    set_err(err, err_size, "unknown option: '%s'", arg);
    return -1;
}

int parse_shipment_args(int argc, char **argv, Shipment *out,
                        char *err, size_t err_size)
{
    memset(out, 0, sizeof(*out));
    out->length_cm = 10.0;  /* default parcel dimensions */
    out->width_cm = 10.0;
    out->height_cm = 10.0;

    if (argc < 2) {
        set_err(err, err_size, "missing arguments: need weight and distance%s", "");
        return -1;
    }
    if (parse_double_strict(argv[0], &out->weight_kg) != 0) {
        set_err(err, err_size, "bad weight: '%s'", argv[0]);
        return -1;
    }
    if (parse_double_strict(argv[1], &out->distance_km) != 0) {
        set_err(err, err_size, "bad distance: '%s'", argv[1]);
        return -1;
    }
    for (int i = 2; i < argc; i++) {
        if (strncmp(argv[i], "--dims=", 7) == 0) {
            char dims[64];
            snprintf(dims, sizeof(dims), "%s", argv[i] + 7);
            /* dims format: LxWxH in cm, e.g. --dims=40x30x20 */
            char *saveptr = NULL;
            char *l = strtok_r(dims, "x", &saveptr);
            char *w = l ? strtok_r(NULL, "x", &saveptr) : NULL;
            char *h = w ? strtok_r(NULL, "x", &saveptr) : NULL;
            double lv, wv, hv;
            if (!l || !w || !h ||
                parse_double_strict(l, &lv) != 0 ||
                parse_double_strict(w, &wv) != 0 ||
                parse_double_strict(h, &hv) != 0) {
                set_err(err, err_size, "bad dimensions: '%s'", argv[i] + 7);
                return -1;
            }
            out->length_cm = lv;
            out->width_cm = wv;
            out->height_cm = hv;
        } else if (apply_option(out, argv[i], err, err_size) != 0) {
            return -1;
        }
    }
    return 0;
}

/* Split one CSV line into fields in place. Returns field count. */
static int split_csv(char *line, char *fields[], int max_fields)
{
    int count = 0;
    char *p = line;
    while (count < max_fields) {
        fields[count++] = p;
        char *comma = strchr(p, ',');
        if (comma == NULL) {
            break;
        }
        *comma = '\0';
        p = comma + 1;
    }
    return count;
}

static int csv_flag(const char *text, int *out)
{
    int value = 0;
    if (parse_int_strict(text, &value) != 0) {
        return -1;
    }
    if (value != 0 && value != 1) {
        return -1;
    }
    *out = value;
    return 0;
}

int parse_csv_shipment(const char *line, Shipment *out,
                       char *err, size_t err_size)
{
    memset(out, 0, sizeof(*out));

    char work[512];
    snprintf(work, sizeof(work), "%s", line);
    /* trim trailing newline / carriage return */
    size_t len = strlen(work);
    while (len > 0 && (work[len - 1] == '\n' || work[len - 1] == '\r')) {
        work[--len] = '\0';
    }

    char *fields[8];
    int n = split_csv(work, fields, 8);
    if (n != 8) {
        set_err(err, err_size, "expected 8 comma-separated fields", "");
        return -1;
    }

    if (parse_double_strict(fields[0], &out->weight_kg) != 0) {
        set_err(err, err_size, "bad weight: '%s'", fields[0]);
        return -1;
    }
    if (parse_double_strict(fields[1], &out->distance_km) != 0) {
        set_err(err, err_size, "bad distance: '%s'", fields[1]);
        return -1;
    }
    if (parse_double_strict(fields[2], &out->length_cm) != 0 ||
        parse_double_strict(fields[3], &out->width_cm) != 0 ||
        parse_double_strict(fields[4], &out->height_cm) != 0) {
        set_err(err, err_size, "bad dimensions in columns 3-5", "");
        return -1;
    }
    if (csv_flag(fields[5], &out->express) != 0) {
        set_err(err, err_size, "bad express flag: '%s'", fields[5]);
        return -1;
    }
    if (csv_flag(fields[6], &out->fragile) != 0) {
        set_err(err, err_size, "bad fragile flag: '%s'", fields[6]);
        return -1;
    }
    if (parse_double_strict(fields[7], &out->insured_value) != 0) {
        set_err(err, err_size, "bad insured value: '%s'", fields[7]);
        return -1;
    }
    return 0;
}
