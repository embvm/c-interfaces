// SPDX-FileCopyrightText: © 2023 Embedded Artistry LLC <contact@embeddedartistry.com>
// SPDX-License-Identifier: MIT

#include <stdbool.h>
#include <stdint.h>

#ifndef VIRTUAL_PARTICULATE_MATTER_SENSOR_H_
#define VIRTUAL_PARTICULATE_MATTER_SENSOR_H_

/** @file particulate_matter_sensor.h
 * Example particulate matter sensor interface.
 *
 * This header defines the core interfaces for a virtual particulate matter sensor.
 * The interface can be expanded in multiple ways. For a useful study in variations, such as the
 * use of callback functions and support for asynchronous processing, see barometric_sensor.h.
 *
 * ## Modifying the Interfaces
 *
 * There are a number of ways you might modify this interface to suit your needs:
 *
 * - Change the type of the measured parameter (e.g., to a float)
 * - Change the fixed-point format (e.g., to adjust precision, or for a standard
 *   like Q16 across all values in your program so you can simplify math operations)
 * - Using callbacks (see barometric_sensor.h or callback_function.h for an example)
 * - Supporting an asynchronous processing model (see barometric_sensor.h or
 *   asynchronous_interface.h for an example)
 */

// Initial placeholder.
// TODO:
// - Figure out specification of "particle count" (if interested at all)
// - FIgure out specification of what, exactly, the resolution is (PM10, 2.5, 1, etc.)
// - Figure out specification of average particle size
// It is totally concievable that particle concentration is standard, but counts/avg size are not.

/** Virtual Particulate Matter Sensor Interface
 *
 * A standard interface for a device which can compute altitude by measuring barometric pressure.
 * This virtual device provides both pressure and altitude measurements.
 *
 * ## Fundamental Assumptions
 *
 * - The device produces particulate matter readings
 *  - This device reports density in μg/(m^3)
 * - The device will indicate whether the current reading is valid or invalid.
 *
 * ## Implementation Notes
 *
 * - This interface, at its core, appears to be blocking. However, you can still implement this
 *   interface in a non-blocking way. For example, you could always return the most recent altitude
 *   measurement, while there is another thread (or a timer) that handles updates to that
 *   measurement asynchronously.
 */
typedef struct
{
	/** Get the current particle concentration
	 *
	 * If no value for SLP has been supplied, calculations will assume 1013.25 hPa.
	 *
	 * @pre The sensor has been properly initialized by the system.
	 * @pre The sensor parameter is not NULL.
	 * @post If the measurement is valid, the data pointed to by the sensor parameter
	 *       will be updated with the latest reading.
	 * @post If the measurement is invalid, the data pointed to by the sensor parameter
	 *       will remain unchanged.
	 *
	 * @param[inout] concentration Current particle concentration in μg/(m^3).
	 *	concentration is specified as a signed 32-bit fixed-point number in format Q16.
	 *
	 * @returns True if the sample is valid, false if invalid (e.g., an error occurred)
	 */
	bool (*readConcentration)(int32_t* const concentration);
} ParticulateMatterSensor;

#endif // VIRTUAL_PARTICULATE_MATTER_SENSOR_H_
