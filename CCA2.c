#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INTERVALS 24
#define FILENAME "microgrid_daily_log.txt"

// Structure to store parameters for a single time interval
typedef struct {
    int interval_id;
    double solar_power_kw;       // Solar generation in kW
    double wind_power_kw;        // Wind generation in kW
    double total_generation_kw;  // Solar + Wind
    double critical_load_kw;     // Critical load demand in kW
    double non_critical_load_kw; // Non-critical load demand in kW
    double total_demand_kw;      // Total demand before shedding
    double net_power_kw;         // Generation minus Demand (+ve surplus, -ve deficit)
    
    // Battery parameters
    double battery_voltage_v;    // Current battery voltage (V)
    double battery_soc_percent;  // State of Charge (%)
    double battery_capacity_kwh; // Total capacity (kWh)
    double power_exchanged_kw;   // +ve for charging, -ve for discharging
    
    // System status
    double fulfilled_demand_kw;  // Actual demand met
    double demand_fulfilled_pct; // Percentage of demand fulfilled (%)
    int load_shedding_active;    // 1 if non-critical loads were shed, 0 otherwise
    char status_classification[30]; // "Energy Surplus", "Balanced", "Energy Deficit"
} IntervalRecord;

// Function Prototypes
void simulate_microgrid(IntervalRecord records[], int n_intervals, double *battery_soc, double battery_cap);
void generate_report(IntervalRecord records[], int n_intervals);
void save_records_to_file(IntervalRecord records[], int n_intervals);

int main() {
    int n_intervals = 24; // Simulating 24 hours
    IntervalRecord records[MAX_INTERVALS];
    
    // Initial battery parameters
    double battery_capacity_kwh = 100.0; // 100 kWh total capacity
    double current_battery_soc = 50.0;   // Starting at 50% SoC

    // Pre-loaded sample input profiles (Solar, Wind, Critical Load, Non-Critical Load)
    double sample_solar[24]  = {0,0,0,0,0,0.5,5.2,15.8,28.4,42.1,55.0,62.4,60.1,50.3,38.2,22.1,8.4,1.2,0,0,0,0,0,0};
    double sample_wind[24]   = {12.4,14.1,10.2,8.5,9.0,11.2,15.4,18.0,14.2,10.1,8.0,9.5,12.1,14.5,16.2,19.0,22.1,20.4,18.2,15.0,13.2,11.5,10.8,11.0};
    double sample_crit[24]   = {15.0,12.0,10.0,10.0,12.0,18.0,25.0,30.0,28.0,26.0,25.0,26.0,25.0,24.0,26.0,30.0,35.0,40.0,38.0,30.0,25.0,20.0,18.0,16.0};
    double sample_noncrit[24] = {5.0,4.0,3.0,3.0,4.0,6.0,10.0,15.0,12.0,10.0,8.0,10.0,8.0,8.0,10.0,12.0,18.0,20.0,15.0,10.0,8.0,6.0,5.0,5.0};

    printf("====================================================\n");
    printf("   HYBRID RENEWABLE ENERGY MICROGRID SIMULATOR      \n");
    printf("====================================================\n\n");

    // Populate record structures with pre-loaded sample data
    for (int i = 0; i < n_intervals; i++) {
        records[i].interval_id = i + 1;
        records[i].solar_power_kw = sample_solar[i];
        records[i].wind_power_kw = sample_wind[i];
        records[i].critical_load_kw = sample_crit[i];
        records[i].non_critical_load_kw = sample_noncrit[i];
        records[i].battery_capacity_kwh = battery_capacity_kwh;
    }

    // Run simulation engine
    simulate_microgrid(records, n_intervals, &current_battery_soc, battery_capacity_kwh);

    // Generate console report
    generate_report(records, n_intervals);

    // Store records in a file
    save_records_to_file(records, n_intervals);

    printf("\nSimulation complete. Daily log saved to '%s'.\n", FILENAME);
    return 0;
}

// Core Simulation Engine implementing operating rules
void simulate_microgrid(IntervalRecord records[], int n_intervals, double *battery_soc, double battery_cap) {
    double duration_hours = 1.0; // Assuming 1-hour intervals for simplicity

    for (int i = 0; i < n_intervals; i++) {
        // 1. Calculate Total Renewable Generation
        records[i].total_generation_kw = records[i].solar_power_kw + records[i].wind_power_kw;
        records[i].total_demand_kw = records[i].critical_load_kw + records[i].non_critical_load_kw;
        
        // 2. Initial Net Power Calculation (Generation - Demand)
        double net = records[i].total_generation_kw - records[i].total_demand_kw;
        records[i].load_shedding_active = 0;
        records[i].fulfilled_demand_kw = records[i].total_demand_kw;

        // Battery voltage approximation based on SoC (Linear model between 42V (0%) and 54V (100%))
        records[i].battery_soc_percent = *battery_soc;
        records[i].battery_voltage_v = 42.0 + (*battery_soc / 100.0) * (54.0 - 42.0);

        if (net > 0.0) {
            // --- ENERGY SURPLUS CONDITION ---
            double excess_power = net;
            double max_charge_power = (100.0 - *battery_soc) / 100.0 * battery_cap / duration_hours;

            if (excess_power <= max_charge_power) {
                records[i].power_exchanged_kw = excess_power; // Charging (+ve)
                *battery_soc += (excess_power * duration_hours / battery_cap) * 100.0;
            } else {
                records[i].power_exchanged_kw = max_charge_power;
                *battery_soc = 100.0;
            }

            strcpy(records[i].status_classification, "Energy Surplus");
            records[i].net_power_kw = net;

        } else if (net < 0.0) {
            // --- ENERGY DEFICIT CONDITION ---
            double deficit = -net;
            double max_discharge_power = (*battery_soc / 100.0) * battery_cap / duration_hours;

            if (max_discharge_power >= deficit) {
                records[i].power_exchanged_kw = -deficit; // Discharging (-ve)
                *battery_soc -= (deficit * duration_hours / battery_cap) * 100.0;
                strcpy(records[i].status_classification, "Balanced (Battery Backed)");
                records[i].net_power_kw = 0.0; 
            } else {
                double available_from_battery = max_discharge_power;
                *battery_soc = 0.0; // Battery depleted
                records[i].power_exchanged_kw = -available_from_battery;

                double remaining_deficit = deficit - available_from_battery;

                // Prioritize loads: Critical loads must be met first. Shed non-critical loads.
                if (remaining_deficit <= records[i].non_critical_load_kw) {
                    records[i].fulfilled_demand_kw = records[i].total_demand_kw - remaining_deficit;
                    records[i].load_shedding_active = 1;
                } else {
                    records[i].fulfilled_demand_kw = records[i].critical_load_kw + available_from_battery;
                    records[i].load_shedding_active = 1;
                }
                strcpy(records[i].status_classification, "Energy Deficit");
                records[i].net_power_kw = net;
            }
        } else {
            records[i].power_exchanged_kw = 0.0;
            records[i].net_power_kw = 0.0;
            strcpy(records[i].status_classification, "Balanced");
        }

        // Calculate percentage of demand fulfilled
        records[i].demand_fulfilled_pct = (records[i].fulfilled_demand_kw / records[i].total_demand_kw) * 100.0;
        if (records[i].demand_fulfilled_pct > 100.0) records[i].demand_fulfilled_pct = 100.0;
    }
}

// Generate formatted energy distribution report
void generate_report(IntervalRecord records[], int n_intervals) {
    printf("\n=========================================================================================================\n");
    printf("                                  MICROGRID ENERGY DISTRIBUTION REPORT                                   \n");
    printf("=========================================================================================================\n");
    printf("Hr | Solar(kW) | Wind(kW) | TotalGen | TotalDem | Net(kW) | BatSoC(%%) | BatPower | Status\n");
    printf("---------------------------------------------------------------------------------------------------------\n");

    double total_gen_sum = 0, total_dem_sum = 0;

    for (int i = 0; i < n_intervals; i++) {
        printf("%2d | %9.2f | %8.2f | %8.2f | %8.2f | %7.2f | %8.1f%% | %8.2f | %s\n",
               records[i].interval_id,
               records[i].solar_power_kw,
               records[i].wind_power_kw,
               records[i].total_generation_kw,
               records[i].total_demand_kw,
               records[i].net_power_kw,
               records[i].battery_soc_percent,
               records[i].power_exchanged_kw,
               records[i].status_classification);

        total_gen_sum += records[i].total_generation_kw;
        total_dem_sum += records[i].total_demand_kw;
    }

    printf("---------------------------------------------------------------------------------------------------------\n");
    printf("SUMMARY: Total Generation = %.2f kWh | Total Demand = %.2f kWh\n", total_gen_sum, total_dem_sum);
    printf("Overall Renewable Fulfillment Ratio: %.2f%%\n", (total_gen_sum / total_dem_sum) * 100.0);
    printf("=========================================================================================================\n");
}

// Save records into a daily log file
void save_records_to_file(IntervalRecord records[], int n_intervals) {
    FILE *file = fopen(FILENAME, "w");
    if (file == NULL) {
        printf("Error: Could not open file %s for writing.\n", FILENAME);
        return;
    }

    fprintf(file, "INTERVAL_ID,SOLAR_KW,WIND_KW,TOTAL_GEN_KW,CRITICAL_LOAD_KW,NON_CRITICAL_LOAD_KW,TOTAL_DEMAND_KW,NET_POWER_KW,BATTERY_VOLTAGE_V,BATTERY_SOC_PCT,BATTERY_POWER_KW,DEMAND_FULFILLED_PCT,LOAD_SHEDDING,STATUS\n");

    for (int i = 0; i < n_intervals; i++) {
        fprintf(file, "%d,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%d,%s\n",
                records[i].interval_id,
                records[i].solar_power_kw,
                records[i].wind_power_kw,
                records[i].total_generation_kw,
                records[i].critical_load_kw,
                records[i].non_critical_load_kw,
                records[i].total_demand_kw,
                records[i].net_power_kw,
                records[i].battery_voltage_v,
                records[i].battery_soc_percent,
                records[i].power_exchanged_kw,
                records[i].demand_fulfilled_pct,
                records[i].load_shedding_active,
                records[i].status_classification);
    }

    fclose(file);
}