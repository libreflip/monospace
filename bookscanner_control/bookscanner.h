#ifndef LIBREFLIP_BOOKSCANNER_H
#define LIBREFLIP_BOOKSCANNER_H

#include <Arduino.h>
#include "SFE_BMP180.h"

class Bookscanner {
  public:
    Bookscanner();

    void begin();

    /// Set vacuum pump relay state
    void set_vacuum(bool state);

    /// Set page-separation ("flutter") fan relay state
    void set_fan(bool state);

    /// Set turn-blower ("positive pressure pump") relay state
    void set_blower(bool state);

    /// Set light relay state
    void set_light(bool state);

    /// Atomically de-energize vacuum, fan, and blower (light untouched)
    void all_off();

    /// Single-shot averaged pressure read (mbar), favoring accuracy.
    /// Returns false, leaving `mbar` untouched, if the sensor read failed.
    bool press_once(float &mbar);

    /// Single fast pressure sample (mbar), favoring rate, for streaming.
    /// Returns false, leaving `mbar` untouched, if the sensor read failed.
    bool press_stream_sample(float &mbar);

    /// Set the RGB status LED. r/g/b are host-facing 0..255 values where
    /// 0 = channel off and 255 = channel fully on. The LED is a common-anode
    /// ring (cathodes on D9/D10/D11), so this inverts internally — see
    /// set_led()'s definition; the inversion never leaks onto the wire.
    void set_led(uint8_t r, uint8_t g, uint8_t b);

    /// Poll the debounced button. Returns true exactly once per physical
    /// press (the idle->pressed edge); release is not reported. Must be
    /// called every loop iteration to debounce correctly.
    bool poll_button();

  private:
    SFE_BMP180 bmp180;
    // True once the BMP180's calibration data has been read successfully.
    // Until then every pressure read retries the calibration first.
    bool bmp180_ready;

    bool read_pressure_avg(char oversampling, int n, float &mbar);

    // Button debounce state (see poll_button()).
    int button_last_reading;
    unsigned long button_last_edge_ms;
};

#endif //LIBREFLIP_BOOKSCANNER_H
