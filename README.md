# ARM-BASED-REAL-TIME-AUTOMATIVE-DIGITAL-INSTRUMENT-CLUSTER
# LPC2129 based CAN1 instrument cluster
# 1. Project Overview

This project demonstrates communication between two LPC2129
microcontroller nodes using the CAN (Controller Area Network) protocol.

-   Transmitter node (Node A): Reads temperature, speed, and fuel-level
    sensor values, then sends the data over CAN. It also monitors three
    external interrupt inputs and sends their status changes.
-   Receiver node (Node B): Receives CAN messages, controls three LEDs
    according to the received status codes, and displays temperature,
    speed, and fuel information through UART0.

The supplied p1.ini file contains a Proteus-style virtual panel
configuration with buttons that transmit CAN messages.

# 2. Main Features

-   ADC-based temperature and speed measurement.
-   Ultrasonic-sensor-based fuel-level measurement.
-   CAN1 data transmission and reception.
-   External-interrupt handling for three status inputs.
-   Receiver-side LED indication.
-   UART0 serial output at 9600 baud.
-   Timer1 interrupt used to control periodic sensor-data display.

# 3. Hardware and Software

Hardware indicated by the source code

-   Two LPC2129 development boards (or a simulation containing two
    LPC2129 nodes).
-   CAN bus connection between CAN1 interfaces.
-   Temperature-sensor circuit connected to ADC channel 1.
-   Speed potentiometer connected to ADC channel 2.
-   Ultrasonic sensor for fuel-level measurement.
-   Three external-interrupt input switches.
-   Three receiver-side LEDs.
-   UART0 serial terminal.
-   Suitable regulated power supply and common ground.

  The source files do not provide a complete wiring diagram or identify
  the exact sensor models. Confirm the board pinout and sensor interface
  before wiring real hardware.

# Software

-   An ARM7/LPC2129-compatible C toolchain and device headers.
-   A simulator or hardware-debugging environment that supports the
    LPC2129 and CAN peripherals.
-   A serial-terminal application for viewing UART0 output.
-   The supplied p1.ini virtual-panel configuration, if using the
    matching simulation environment.

# 4. Project File Structure

  -----------------------------------------------------------------------
 # File                                Purpose
  ----------------------------------- -----------------------------------
  main_tx.c                           Transmitter application;
                                      initializes peripherals, reads
                                      sensors, handles external
                                      interrupts, and sends CAN messages.

  sensors_tx.c                        Temperature, speed, and
                                      fuel-reading functions.

  adc_driver_tx.c                     ADC initialization and ADC-channel
                                      reading functions.

  can1_tx_driver.c                    CAN1 initialization and CAN message
                                      transmission.

  delay_tx.c                          Microsecond and millisecond delay
                                      functions used by the transmitter.

  header.h                            Transmitter-side data types, CAN
                                      message structure, and function
                                      declarations.

  main_rx.c                           Receiver application; processes
                                      received CAN messages, controls
                                      LEDs, and prints sensor data
                                      through UART0.

  can1_rx_driver.c                    CAN1 initialization, receive
                                      handling, and CAN receive interrupt
                                      configuration.

  uart0_rx_driver.c                   UART0 initialization,
                                      transmit/receive, string, integer,
                                      and floating-point output
                                      functions.

  delay_rx.c                          Receiver-side millisecond delay
                                      function.

  header(1).h                         Receiver-side data types and
                                      function declarations.

  p1.ini                              Virtual-panel button configuration
                                      for sending test CAN messages.
  -----------------------------------------------------------------------

Keep the two header files associated with their respective transmitter
and receiver source sets. Do not replace one with the other without
checking the declarations required by each application.

# 5. System Operation

# Transmitter node

1.  Initializes CAN1 and ADC.
2.  Configures the external interrupts.
3.  Sets up the CAN message identifiers and data lengths.
4.  Reads temperature from ADC channel 1.
5.  Reads speed from ADC channel 2.
6.  Reads the ultrasonic echo pulse and calculates the fuel value.
7.  Packs the sensor readings into a CAN message with identifier 0x143.
8.  Sends the sensor message periodically, with a 100 ms delay in the
    main loop.
9.  When an external interrupt occurs, toggles the corresponding status
    and sends a one-byte status message with identifier 0x123.

# Receiver node

1.  Initializes Timer1, CAN1, the CAN receive interrupt, and UART0 at
    9600 baud.
2.  Configures three LEDs as outputs.
3.  Receives CAN messages through the CAN1 receive interrupt.
4.  For identifier 0x123, checks the received status byte and turns the
    corresponding LED on or off.
5.  For identifier 0x143, extracts temperature, speed, and fuel values.
6.  Displays the sensor values through UART0 when the Timer1 flag
    indicates that it is time to print.

6. CAN Message Format

# The application uses two CAN identifiers:

  -----------------------------------------------------------------------
    CAN ID            Direction         Meaning           Data
  ----------------- ----------------- ----------------- -----------------
    0x123             Transmitter to    External-input    One status byte
                    receiver          status            in byteA
                    
    0x143             Transmitter to    Sensor readings   byteA contains
                    receiver                            speed and
                                                        temperature;
                                                        byteB contains
                                                        fuel
  -----------------------------------------------------------------------

# Status codes for CAN ID 0x123

#  Status byte   Receiver action
  ------------- -----------------
  0x10          Turn LED1 on
  0x11          Turn LED1 off
  0x12          Turn LED2 on
  0x13          Turn LED2 off
  0x14          Turn LED3 on
  0x15          Turn LED3 off

The transmitter packs the sensor values as follows:

-   byteA = (speed_sum << 16) | (temperature_sum & 0xFFFF)
-   byteB = fuel_value

The receiver extracts the upper 16 bits of byteA as speed and the lower
16 bits as temperature. It divides both accumulated readings by 30
before displaying them.

# 7. Running the Project

1.  Create separate transmitter and receiver projects in the
    LPC2129-compatible development environment.
2.  Add the transmitter source files to the transmitter project:
    -   main_tx.c
    -   sensors_tx.c
    -   adc_driver_tx.c
    -   can1_tx_driver.c
    -   delay_tx.c
3.  Include the transmitter’s header.h.
4.  Add the receiver source files to the receiver project:
    -   main_rx.c
    -   can1_rx_driver.c
    -   uart0_rx_driver.c
    -   delay_rx.c
5.  Include the receiver’s header(1).h (rename it to a convenient
    project-specific name if desired, and update the include statement).
6.  Configure the target for the LPC2129 and add the appropriate device
    header and startup code.
7.  Connect or simulate the CAN1 bus between the two nodes.
8.  Connect the sensor inputs and receiver LEDs according to the actual
    board and circuit pinout.
9.  Build both projects and resolve any toolchain-specific configuration
    issues.
10. Run both nodes. Open a UART terminal at 9600 baud to view receiver
    output.

The supplied p1.ini can be used with its intended virtual-panel
environment for button-based CAN tests. Check that the panel and
receiver use matching CAN identifiers before relying on those tests.

# 8. Important Checks and Current Source-Code Notes

-   Virtual-panel CAN ID mismatch: p1.ini sends button messages using
    CAN ID 0x501 for buttons 1–6, while main_rx.c handles external-input
    status messages only when the CAN ID is 0x123. Those panel messages
    will therefore not trigger the LED-handling cases in the supplied
    receiver code unless the identifiers or receiver handling are made
    consistent.
-   Button 7 test message: p1.ini sends CAN ID 0x143, which is the
    sensor-data ID handled by the receiver. Its test payload is not the
    same as a verified live sensor reading.
-   CAN pin configuration: The transmitter and receiver driver comments
    describe P0.25 differently. Verify the LPC2129 CAN1 pin multiplexing
    and the actual board wiring against the device datasheet and board
    schematic.
-   Sensor calibration: The temperature and speed calculations use fixed
    scaling assumptions in sensors_tx.c. Calibrate them for the actual
    sensor and circuit.
-   Fuel calculation: The current fuel_read() implementation converts
    the ultrasonic distance into 100 - distance (after its distance
    check). Verify that this matches the tank dimensions and desired
    percentage calculation.
-   ADC setup: adc_init() is called from the sensor-reading functions as
    well as from the transmitter main program. This is how the supplied
    code is currently organized; it can be reviewed during optimization.
-   Toolchain compatibility: uart0_float() uses sprintf(). Ensure the
    required standard I/O support is enabled in the selected toolchain.

These notes describe issues or assumptions visible in the supplied
source files; they are not claims that the hardware has been tested.

# 9. Expected Output

When the nodes and peripherals are configured correctly:

-   The transmitter periodically sends sensor readings over CAN.
-   The receiver displays temperature, speed, and fuel information on
    the UART terminal.
-   External interrupt events at the transmitter cause the receiver to
    switch the corresponding LEDs and print status messages such as
    CL=0, HL=0, or IND=0.

Exact displayed values depend on sensor calibration, wiring, and the
input conditions.

# 10. Future Improvements

-   Add sensor calibration and filtering.
-   Convert the fuel measurement into a percentage using the actual tank
    dimensions.
-   Validate CAN message identifiers, DLC values, and payload ranges.
-   Make the virtual-panel CAN identifiers consistent with the receiver
    application.
-   Add a circuit diagram, board pin mapping, and test photographs to
    the project documentation.

# 11. Author / Project Information

-   Project: ARM BASED REAL TIME AUTOMATIVE DIGITAL INSTRUMENT CLUSTER 
-   Platform: ARM7 / LPC2129
-   Communication: CAN1 and UART0
-   Status: Docum
