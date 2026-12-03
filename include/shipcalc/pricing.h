#ifndef SHIPCALC_PRICING_H
#define SHIPCALC_PRICING_H

#include <stddef.h>

/* Result codes returned by the pricing engine. */
typedef enum {
    QUOTE_OK = 0,
    ERR_BAD_WEIGHT,
    ERR_OVERWEIGHT,
    ERR_BAD_DISTANCE,
    ERR_BAD_VALUE
} QuoteStatus;

/* Carrier service level. */
typedef enum {
    SERVICE_STANDARD = 0,
    SERVICE_EXPRESS = 1
} ServiceType;

/* A shipment as entered by the user (CLI args or CSV row). */
typedef struct {
    double weight_kg;      /* actual weight                      */
    double length_cm;      /* used for volumetric weight         */
    double width_cm;
    double height_cm;
    double distance_km;    /* shipping distance                  */
    int    express;        /* 0 = standard, 1 = express          */
    int    fragile;        /* 0 = no, 1 = fragile handling       */
    double insured_value;  /* declared value, 0 = not insured    */
} Shipment;

/* The price breakdown produced by the pricing engine. */
typedef struct {
    QuoteStatus status;
    double billable_kg;    /* max(actual, volumetric)            */
    double base_cost;      /* weight tier + distance zone        */
    double surcharges;     /* fragile + insurance                */
    double discount;       /* volume discount (subtract)         */
    double total;          /* final price                        */
    char   zone;           /* distance zone 'A'..'D'             */
} Quote;

/* Business limits and knobs (kept here so the demo has clear constants). */
#define SHIPCALC_MAX_WEIGHT_KG   30.0
#define SHIPCALC_VOLUMETRIC_DIVISOR 5000.0
#define SHIPCALC_BULK_WEIGHT_KG  25.0
#define SHIPCALC_PALLET_FEE      30.0

double volumetric_weight_kg(double length_cm, double width_cm, double height_cm);

const char *quote_status_text(QuoteStatus status);

/* Fills 'quote' from 'in'. Always returns via quote->status; when the
 * status is not QUOTE_OK the numeric fields are left zeroed. */
Quote calculate_quote(const Shipment *in);

void print_rates(void);

#endif /* SHIPCALC_PRICING_H */
