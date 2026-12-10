#ifndef MQ3_DISPLAY_PLOT_H
#define MQ3_DISPLAY_PLOT_H

/* Call with: unsigned char y_sensor = (unsigned char)ScaleMq3ToBandY(temp2); */

#define MQ3_RAW_MIN        1200U
#define MQ3_RAW_MAX        3500U

#define PLOT_Y_BAND_MIN    18U
#define PLOT_Y_BAND_MAX    59U

static inline unsigned int ScaleMq3ToBandY(unsigned int raw)
{
    unsigned int scaled;

    if (raw <= MQ3_RAW_MIN)
    {
        return PLOT_Y_BAND_MIN;
    }
    if (raw >= MQ3_RAW_MAX)
    {
        return PLOT_Y_BAND_MAX;
    }

    scaled = PLOT_Y_BAND_MIN + ((raw - MQ3_RAW_MIN) / 56U);

    if (scaled > PLOT_Y_BAND_MAX)
    {
        return PLOT_Y_BAND_MAX;
    }

    return scaled;
}

#endif /* MQ3_DISPLAY_PLOT_H */