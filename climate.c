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
#include <stdbool.h>


#define NUM_STATES 50


struct climate_info {
    char code[3];
    unsigned long num_records;
    double sum_humidity;
    double sum_temperature;
    double sum_cloud_cover;
    double max_temperature;
    double min_temperature;
    time_t max_temperature_timestamp;
    time_t min_temperature_timestamp;
    unsigned long lightining_strikes;
    unsigned long records_with_snow;

};

void analyze_file(FILE *file, struct climate_info *states[], int num_states);
void print_report(struct climate_info *states[], int num_states);

int main(int argc, char *argv[]) {



    if (argc < 2) {
        printf("Usage: %s tdv_file1 tdv_file2 ... tdv_fileN \n", argv[0]);
        return EXIT_FAILURE;

    }
    /* Let's create an array to store our state data in. As we know, there are
     * 50 US states. */
    struct climate_info *states[NUM_STATES] = { NULL };

    int i;
    for (i = 1; i < argc; ++i) {
        /* TODO: Open the file for reading */
        FILE *fp = fopen(argv[i], "r");

        //checks for null and verifies that file can be opened
        if (fp == NULL) {
            printf("ERROR can't open file: %s\n", argv[i]);
            continue;
        }
       //analyzes files
        printf("Opening file: %s\n", argv[i]);
        analyze_file(fp, states, NUM_STATES);
        //makes sure to close folder
        fclose(fp);
    }

    /* Now that we have recorded data for each file, we'll summarize them: */
    print_report(states, NUM_STATES);

    //iterates through to free memory
    for (i = 0; i < NUM_STATES; ++i) {
        free(states[i]);
    }

    return 0;
}

void analyze_file(FILE *file, struct climate_info **states, int num_states) {
    const int line_sz = 100;
    char line[line_sz];
    while (fgets(line, line_sz, file) != NULL) {

        char *state_code = strtok(line,"\t");

        //time stamp (converting to seconds)
        char *token = strtok(NULL, "\t");
        time_t timestamp = (time_t)(atol(token) /1000);

        //skipping geolocation
        token = strtok(NULL, "\t");

        //humidity
        token = strtok(NULL, "\t");
        double humidity = atof(token);

        //snow
        token = strtok(NULL, "\t");
        bool snow = (atof(token) != 0);

        //cloud cover
        token = strtok(NULL, "\t");
        double cloud_cover = atof(token);

        //lightning
        token = strtok(NULL, "\t");
        bool lightning = (atof(token) != 0);

        //skipping pressure
        token = strtok(NULL, "\t");

        //temperature in Kelvin
        token = strtok(NULL, "\t");
        double temperature = atof(token);

        //finding if the state is in the array or not
        struct climate_info *info = NULL;
        int empty_indx = -1;
        int i;

        for (i = 0; i < num_states; ++i) {
            if (states[i] != NULL && strcmp(states[i]->code, state_code) == 0) {
                info = states[i];
                break;
            }

            else if (states[i] == NULL && empty_indx == -1) {
                empty_indx = i;
            }
        }

        //if the state is not in array, then entering it is needed
        if (info == NULL) {
            if (empty_indx == -1) {
                continue;
            }

            info = calloc(1, sizeof(struct climate_info));

            if (info == NULL) {
                continue;
            }

            strcpy(info->code, state_code);
            states[empty_indx] = info;
        }

        //initializing the maximum and minimum using the first record
        if (info->num_records == 0) {
            info->max_temperature = temperature;
            info->min_temperature = temperature;

            info->max_temperature_timestamp = timestamp;
            info->min_temperature_timestamp = timestamp;
        }

        //record is updated by count and averages
        info->num_records++;

        info->sum_humidity += humidity;
        info->sum_temperature += temperature;
        info->sum_cloud_cover += cloud_cover;

        //counting records with the snow and the lighting
        if (snow) {
            info->records_with_snow++;
        }

        if (lightning) {
            info->lightining_strikes++;
        }

        //updating a maximum temp and its timestamp
        if (temperature > info->max_temperature){
            info->max_temperature = temperature;
            info->max_temperature_timestamp = timestamp;
        }
        //updating the minimum temp and its timestamp
        if (temperature < info->min_temperature) {
            info->min_temperature = temperature;
            info->min_temperature_timestamp = timestamp;
        }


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

            //convertion of average, max, and min temps to Fahrenheit
            double avg_temperature = (info->sum_temperature / info->num_records) * 1.8 - 459.67;
            double max_temp = info->max_temperature * 1.8 - 459.67;
            double min_temp = info->min_temperature * 1.8 - 459.67;

            //printing state info
            printf("-- State: %s -- ", info->code);
            printf("Number of Records: %lu\n", info->num_records);
            printf("Average Humidity: %.1f%%\n", info->sum_humidity / info->num_records);
            printf("Average Temperature: %.1fF\n", avg_temperature);
            printf("Max Temperature: %.1fF\n", max_temp);
            printf("Max Temperature on: %s", ctime(&info->max_temperature_timestamp));
            printf("Min Temperature: %.1fF\n", min_temp);
            printf("Min Temperature on: %s", ctime(&info->min_temperature_timestamp));
            printf("Lightning Strikes: %lu\n", info->lightining_strikes);
            printf("Records with Snow Cover: %lu\n", info->records_with_snow);
            printf("Average Cloud Cover: %.1f%%\n", info->sum_cloud_cover / info->num_records);


        }
    }

}
