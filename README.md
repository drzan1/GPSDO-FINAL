# GPSDO-FINAL
Final working version of the GPS-disciplined oscillator (GPSDO) project.

This version represents the completed and fully functional design, following the improvements and lessons learned from the previous prototypes.

The GPSDO uses a GPS receiver ATGM336H GPS+BDS module as a long-term frequency reference, providing a 1PPS timing signal to an STM32 microcontroller. The microcontroller measures the frequency of a voltage-controlled crystal oscillator (VCXO) and continuously adjusts its control voltage through a DAC to keep the output frequency aligned with the reference.

The hardware includes a redesigned frequency generation and division circuit, a custom frequency calibration circuit, and dedicated output stages for generating the required frequency signals.

The firmware implements frequency measurement, automatic frequency correction, GPS communication, and system monitoring.

Experimental results

The system was evaluated through short-term and long-term frequency stability tests. During normal locked operation, the output frequency generally remained within ±1 Hz of its nominal value (10MHz). The largest observed short-term deviation was approximately 2 Hz, after which the control loop responded and brought the frequency closer to its nominal value.

Long-term stability was evaluated through continuous operation tests lasting up to eight hours, as well as an additional 24-hour measurement. Frequency measurements were recorded for subsequent analysis.

The system was also evaluated under GPS PPS signal loss. When the PPS signal is lost, the DAC retains its last set value and the VCXO continues generating an output signal. However, active frequency correction stops, meaning that the output frequency can gradually drift due to temperature changes and other environmental influences.

GPSDO V3 is the final working prototype and the recommended version for use and further development.

![GPSDO-FINAL](KONCNOVEZJE.png)
