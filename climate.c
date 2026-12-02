/**
 * climate.c
 *
 * Performs analysis on climate data provided by the
 * National Oceanic and Atmospheric Administration (NOAA).
 *
 * Input:    Tab-delimited file(s) to analyze.
 * Output:   Summary information about the data.
 *
 * Compile:  run make
 *
 * Example Run:      ./climate data_tn.tdv data_wa.tdv
 *
 *
 * Opening file: data_tn.tdv
 * Opening file: data_wa.tdv
 * States found: TN WA
 * -- State: TN --
 * Number of Records: 17097
 * Average Humidity: 49.4%
 * Average Temperature: 58.3F
 * Max Temperature: 110.4F 
 * Max Temperatuer on: Mon Aug  3 11:00:00 2015
 * Min Temperature: -11.1F
 * Min Temperature on: Fri Feb 20 04:00:00 2015
 * Lightning Strikes: 781
 * Records with Snow Cover: 107
 * Average Cloud Cover: 53.0%
 * -- State: WA --
 * Number of Records: 48357
 * Average Humidity: 61.3%
 * Average Temperature: 52.9F
 * Max Temperature: 125.7F
 * Max Temperature on: Sun Jun 28 17:00:00 2015
 * Min Temperature: -18.7F 
 * Min Temperature on: Wed Dec 30 04:00:00 2015
 * Lightning Strikes: 1190
 * Records with Snow Cover: 1383
 * Average Cloud Cover: 54.5%
 *
 * TDV format:
 *
 * CA» 1428300000000»  9prcjqk3yc80»   93.0»   0.0»100.0»  0.0»95644.0»277.58716
 * CA» 1430308800000»  9prc9sgwvw80»   4.0»0.0»100.0»  0.0»99226.0»282.63037
 * CA» 1428559200000»  9prrremmdqxb»   61.0»   0.0»0.0»0.0»102112.0»   285.07513
 * CA» 1428192000000»  9prkzkcdypgz»   57.0»   0.0»100.0»  0.0»101765.0» 285.21332
 * CA» 1428170400000»  9prdd41tbzeb»   73.0»   0.0»22.0»   0.0»102074.0» 285.10425
 * CA» 1429768800000»  9pr60tz83r2p»   38.0»   0.0»0.0»0.0»101679.0»   283.9342
 * CA» 1428127200000»  9prj93myxe80»   98.0»   0.0»100.0»  0.0»102343.0» 285.75
 * CA» 1428408000000»  9pr49b49zs7z»   93.0»   0.0»100.0»  0.0»100645.0» 285.82413
 *
 * Each field is separated by a tab character \t and ends with a newline \n.
 *
 * Fields:
 *      state code (e.g., CA, TX, etc),
 *      timestamp (time of observation as a UNIX timestamp),
 *      geolocation (geohash string),
 *      humidity (0 - 100%),
 *      snow (1 = snow present, 0 = no snow),
 *      cloud cover (0 - 100%),
 *      lightning strikes (1 = lightning strike, 0 = no lightning),
 *      pressure (Pa),
 *      surface temperature (Kelvin)
 */

#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define NUM_STATES 50

/* TODO: Add elements to the climate_info struct as necessary. */
struct climate_info {
    char code[3];
    unsigned long num_records;
    double sum_humidity;
    long double sum_temperature;
    double sum_cloud_cover;
    double max_temperature;
    double min_temperature;
    time_t max_temperature_timestamp;
    time_t min_temperature_timestamp;
    unsigned long lightining_strikes;
    unsigned long snow;

};

void analyze_file(FILE *file, struct climate_info *states[], int num_states);
void print_report(struct climate_info *states[], int num_states);

int main(int argc, char *argv[]) {

    /* TODO: fix this conditional. You should be able to read multiple files. */

    while (argc < 2) {
        printf("Usage: %s tdv_file1 tdv_file2 ... tdv_fileN \n", argv[0]);
        return EXIT_FAILURE;

    }
    /* Let's create an array to store our state data in. As we know, there are
     * 50 US states. */
    struct climate_info *states[NUM_STATES] = { NULL };

    int i;
    for (i = 1; i < argc; ++i) {
        /* TODO: Open the file for reading */
        File * fp = fopen(argv[i], "r");

        /* TODO: If the file doesn't exist, print an error message and move on
         * to the next file. */
        if (fp == NULL) {
            printf("ERROR can't open file: %s\n", argv[i]);
            continue;
        }
        /* TODO: Analyze the file */
        printf("Opening file: %s\n", argv[i]);
        analyze_file(file, states, NUM_STATES);
        fclose(fp);
    }

    /* Now that we have recorded data for each file, we'll summarize them: */
    print_report(states, NUM_STATES);

    return 0;
}

void analyze_file(FILE *file, struct climate_info **states, int num_states) {
    const int line_sz = 100;
    char line[line_sz];
    while (fgets(line, line_sz, file) != NULL) {

        char *state_code = strtok(line, "\t");
        char *token = strtok(NULL, "\t");

        //time stamp (converting to seconds)
        time_t timestamp = (time_t)(atol(token) /1000);

        token = strtok(NULL, "\t");

        //humidity
        double humidity = strtok(NULL, "\t");

        //snow
        token = strtok(NULL, "\t");
        bool snow = (atof(token) != 0);

        //cloud cover
        token strtok(NULL, "\t");
        bool lightining = (atof(token) != 0);

        //skip pressure
        token = strtok(NULL, "\t");

        //temperature
        token = strtok(NULL, "\t");
        double temperature = atof(token);

        info->num_records++;

        info->sum_humidity += humidity;
        info->sum_temperature += temperature;
        info->sum_cloud_cover += cloud_cover;

        info->snow = info->snow || snow;
        info->lightining_strikes = info->ligthning_strikes || lightining;

        if (temperature > info->max_temperature){

            info->max_temperature = temperature;
            info->max_temperature_timestamp = timestamp;

        }

        if (temperature < info->min_temperature) {
            info->min_temperature = temperature;
            info->min_temperature_timestamp = timestamp;
        }


        info->max_temperature = temperature;
        info->min_temperature = temperature;

        info->max_temperature_timestamp = timestamp;
        info->min_temperature_timestamp = timestamp;

        /* TODO: We need to do a few things here:
         *
         *       * Tokenize the line.
         *       * Determine what state the line is for. This will be the state
         *         code, stored as our first token.
         *       * If our states array doesn't have a climate_info entry for
         *         this state, then we need to allocate memory for it and put it
         *         in the next open place in the array. Otherwise, we reuse the
         *         existing entry.
         *       * Update the climate_info structure as necessary.
         */

    }
}

void print_report(struct climate_info *states[], int num_states) {
    printf("States found:\n");
    int i;
    for (i = 0; i < num_states; ++i) {
        if (states[i] != NULL) {
            struct climate_info *info = states[i];
            printf("%s ", info->code);

        }
    }
    printf("\n");

    //Prints info for states
    for (i = 0; i < num_states; ++i) {
        if (states[i] != NULL) {
            struct climate_info *info = states[i];

            printf("-- State: %s -- \n", info->code);

            printf("Number of Records: %lu\n", info->num_records);

            printf("Average Humidity: %.1f%%\n", info->sum_humidity / info->num_records);

            printf("Average Temperature: %.1fF\n", info->max_temperature);

            printf("Max Temperature: %.1fF\n", info->max_temperature);

            printf("Max Temperature on: %s", ctime(&info->max_temperature_timestamp));

            printf("Min Temperature: %.1fF\n", info->min_temperature);

            printf("Min Temperature on: %s", ctime(&info->min_temperature_timestamp));

            printf("Lightning Strikes: %lu\n", info->lightning_strikes);

            printf("Records with Snow Cover: %lu\n", info->records_with_snow);

            printf("Average Cloud Cover: %.1f%%\n", info->sum_cloud_cover / info->num_records);


        }
    }







    /* TODO: Print out the summary for each state. See format above. */
}
