#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <stddef.h>

#define MAX_DEVICES 2
#define MAX_DATA_POINTS 2

typedef struct {
    const char *timestamp;
    const char *meter_datetime;
    float total_m3;
    const char *status;
} DataPoint;

typedef struct {
    const char *media;
    const char *meter;
    const char *deviceId;
    const char *unit;
    size_t data_count;
    DataPoint data[MAX_DATA_POINTS];
} DeviceReading;

typedef struct {
    const char *gatewayId;
    const char *date;
    const char *deviceType;
    int interval_minutes;
    int total_readings;
    size_t device_count;
    DeviceReading devices[MAX_DEVICES];
} GatewayData;

int serialize_to_json(
    const GatewayData *input,
    char *output,
    size_t output_size
);

#endif
