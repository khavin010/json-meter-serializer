#include "serializer.h"
#include <stdio.h>

int serialize_to_json(
    const GatewayData *input,
    char *output,
    size_t output_size
) {
    int written = 0;

    written += snprintf(
        output + written,
        output_size - written,
        "[{"
        "\"gatewayId\":\"%s\","
        "\"date\":\"%s\","
        "\"deviceType\":\"%s\","
        "\"interval_minutes\":%d,"
        "\"total_readings\":%d,"
        "\"values\":{"
        "\"device_count\":%zu,"
        "\"readings\":[",
        input->gatewayId,
        input->date,
        input->deviceType,
        input->interval_minutes,
        input->total_readings,
        input->device_count
    );

    for (size_t i = 0; i < input->device_count; i++) {
        const DeviceReading *dev = &input->devices[i];

        written += snprintf(
            output + written,
            output_size - written,
            "{"
            "\"media\":\"%s\","
            "\"meter\":\"%s\","
            "\"deviceId\":\"%s\","
            "\"unit\":\"%s\","
            "\"data\":[",
            dev->media,
            dev->meter,
            dev->deviceId,
            dev->unit
        );

        for (size_t j = 0; j < dev->data_count; j++) {
            const DataPoint *dp = &dev->data[j];

            written += snprintf(
                output + written,
                output_size - written,
                "{"
                "\"timestamp\":\"%s\","
                "\"meter_datetime\":\"%s\","
                "\"total_m3\":%.3f,"
                "\"status\":\"%s\""
                "}%s",
                dp->timestamp,
                dp->meter_datetime,
                dp->total_m3,
                dp->status,
                (j + 1 < dev->data_count) ? "," : ""
            );
        }

        written += snprintf(
            output + written,
            output_size - written,
            "]}"
            "%s",
            (i + 1 < input->device_count) ? "," : ""
        );
    }

    written += snprintf(output + written, output_size - written, "]}}]");

    if ((size_t)written >= output_size) {
        return -1;
    }

    return written;
}
