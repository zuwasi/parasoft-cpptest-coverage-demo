/* shipcalc pricing engine.
 *
 * Deliberately branch-rich so the coverage demo has many paths to
 * exercise: weight tiers, distance zones, service level, fragile
 * handling, insurance and a volume discount ladder. */
#include "shipcalc/pricing.h"
#include <stdio.h>

double volumetric_weight_kg(double length_cm, double width_cm, double height_cm)
{
    return (length_cm * width_cm * height_cm) / SHIPCALC_VOLUMETRIC_DIVISOR;
}

const char *quote_status_text(QuoteStatus status)
{
    switch (status) {
    case QUOTE_OK:        return "OK";
    case ERR_BAD_WEIGHT:  return "invalid weight";
    case ERR_OVERWEIGHT:  return "overweight (limit is 30.0 kg)";
    case ERR_BAD_DISTANCE:return "invalid distance";
    case ERR_BAD_VALUE:   return "invalid insured value";
    default:              return "unknown status";
    }
}

/* Weight tier base price. */
static double weight_tier_base(double kg)
{
    if (kg <= 1.0) {
        return 8.0;
    } else if (kg <= 5.0) {
        return 12.0;
    } else if (kg <= 20.0) {
        return 25.0;
    }
    return 40.0;
}

/* Distance zone: returns the zone letter and adds the zone surcharge. */
static char distance_zone(double km, double base, double *zone_fee)
{
    if (km <= 100.0) {
        *zone_fee = 0.0;
        return 'A';
    } else if (km <= 500.0) {
        *zone_fee = base * 0.25;
        return 'B';
    } else if (km <= 1000.0) {
        *zone_fee = base * 0.50;
        return 'C';
    }
    *zone_fee = base * 1.00;
    return 'D';
}

/* Volume discount ladder based on the subtotal. */
static double volume_discount(double subtotal)
{
    if (subtotal > 100.0) {
        return subtotal * 0.10;
    } else if (subtotal > 60.0) {
        return subtotal * 0.05;
    }
    return 0.0;
}

/* Insurance premium: cheaper relative rate above 1000. */
static double insurance_premium(double insured_value)
{
    if (insured_value <= 0.0) {
        return 0.0;
    }
    if (insured_value > 1000.0) {
        return insured_value * 0.01;
    }
    return insured_value * 0.015;
}

Quote calculate_quote(const Shipment *in)
{
    Quote q;
    q.status = QUOTE_OK;
    q.billable_kg = 0.0;
    q.base_cost = 0.0;
    q.surcharges = 0.0;
    q.discount = 0.0;
    q.total = 0.0;
    q.zone = '-';

    if (!(in->weight_kg > 0.0)) {
        q.status = ERR_BAD_WEIGHT;
        return q;
    }
    if (in->weight_kg > SHIPCALC_MAX_WEIGHT_KG) {
        q.status = ERR_OVERWEIGHT;
        return q;
    }
    if (!(in->distance_km > 0.0)) {
        q.status = ERR_BAD_DISTANCE;
        return q;
    }
    if (in->insured_value < 0.0) {
        q.status = ERR_BAD_VALUE;
        return q;
    }

    double vol = volumetric_weight_kg(in->length_cm, in->width_cm,
                                      in->height_cm);
    double billable = in->weight_kg;
    if (vol > billable) {
        billable = vol;
    }
    q.billable_kg = billable;

    double base = weight_tier_base(billable);
    double zone_fee = 0.0;
    q.zone = distance_zone(in->distance_km, base, &zone_fee);
    q.base_cost = base + zone_fee;

    double surcharges = 0.0;
    if (in->fragile) {
        surcharges += 15.0;
    }
    surcharges += insurance_premium(in->insured_value);
    if (billable >= SHIPCALC_BULK_WEIGHT_KG) {
        surcharges += SHIPCALC_PALLET_FEE;
    }
    q.surcharges = surcharges;

    double subtotal = q.base_cost + surcharges;
    q.discount = volume_discount(subtotal);

    double after_discount = subtotal - q.discount;
    if (in->express) {
        after_discount *= 1.8;
    }
    q.total = after_discount;
    return q;
}

void print_rates(void)
{
    printf("shipcalc rate card\n");
    printf("------------------\n");
    printf("Weight tiers (base price):\n");
    printf("  up to   1 kg : 8.00\n");
    printf("  up to   5 kg : 12.00\n");
    printf("  up to  20 kg : 25.00\n");
    printf("  over    20 kg: 40.00 (limit 30 kg)\n");
    printf("Distance zones (surcharge on base price):\n");
    printf("  zone A: up to    100 km : +0 %%\n");
    printf("  zone B: up to    500 km : +25 %%\n");
    printf("  zone C: up to   1000 km : +50 %%\n");
    printf("  zone D: over    1000 km : +100 %%\n");
    printf("Options:\n");
    printf("  --express            : multiply final price by 1.8\n");
    printf("  --fragile            : add 15.00 handling fee\n");
    printf("  --insurance=<value>  : 1.5 %% fee (1 %% above 1000.00)\n");
    printf("Volume discount on subtotal:\n");
    printf("  over     60.00 : 5 %%\n");
    printf("  over    100.00 : 10 %%\n");
    printf("Volumetric weight: l*w*h / %d cm3 per kg\n",
           (int)SHIPCALC_VOLUMETRIC_DIVISOR);
}
