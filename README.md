# STM32G431 NCP CAN FD demo

Two STM32G431 nodes can exchange NCP messages over CAN FD using their built-in FDCAN1 peripherals and one MCP2562FD transceiver per node. The MCP2562FD is a physical-layer transceiver, not an SPI CAN controller. This project targets STM32G431KBT6; check your board's schematic for the header locations of PA11 and PA12.

## Connections

### What you need

- Two STM32G431 boards and two MCP2562FD transceivers, one per board.
- Four 100 nF ceramic capacitors, two for each transceiver.
- Two 120 Ω resistors, connecting wire and a twisted pair for the CAN bus.
- A regulated 5 V supply and a regulated 3.3 V supply at each node. These may come from the respective board if its power arrangement provides them.

Disconnect power from both nodes while wiring. Check that each chip is marked **MCP2562FD**: its pin 5 is VIO. Other MCP256x variants can have a different function on pin 5. For the 8-pin package, locate the notch or pin-1 dot and check the package pin numbering before connecting it. The diagram below is viewed from the top, with the notch at the top:

```text
                     notch
                    ┌─∪─┐
  TXD           1 ──┤   ├── 8  STBY
  VSS           2 ──┤   ├── 7  CANH
  VDD           3 ──┤   ├── 6  CANL
  RXD           4 ──┤   ├── 5  VIO
                    └───┘
                 MCP2562FD
```

### Wire each G4 to its transceiver

Repeat these connections independently for node A and node B. The project configures PA12 as FDCAN1 TX and PA11 as FDCAN1 RX. Use the **PA12** and **PA11** labels or your G4 board's schematic to find the correct header contacts: the project identifies the MCU as STM32G431KBT6, but does not identify a specific board or its connector numbering.

| MCP2562FD pin | Connect to | Purpose |
| --- | --- | --- |
| 1 TXD | G4 PA12 (FDCAN1_TX, AF9) | MCU transmit to transceiver |
| 2 VSS | G4 GND | Ground |
| 3 VDD | Local regulated 5 V | Transceiver supply; 100 nF to VSS close to the chip |
| 4 RXD | G4 PA11 (FDCAN1_RX, AF9) | Transceiver receive to MCU |
| 5 VIO | Local regulated 3.3 V | Logic supply; 100 nF to VSS close to the chip |
| 6 CANL | Other node CANL | CAN bus low |
| 7 CANH | Other node CANH | CAN bus high |
| 8 STBY | GND | Normal operating mode |

For each chip, connect a 100 nF capacitor directly between pins 3 (VDD) and 2 (VSS), and another between pins 5 (VIO) and 2 (VSS). Place both capacitors close to the chip. Connect pin 8 directly to ground so the transceiver is in normal mode. TXD connects to PA12 and RXD to PA11; neither CANH nor CANL connects directly to an MCU pin.

### Connect the two nodes

```text
 Node A                                                   Node B
 G4 PA12 ── MCP pin 1 TXD                    TXD pin 1 MCP ── PA12 G4
 G4 PA11 ── MCP pin 4 RXD                    RXD pin 4 MCP ── PA11 G4
 G4 GND  ── MCP pin 2 VSS ───── common ground ─── VSS pin 2 MCP ── G4 GND
                   pin 7 CANH ═══════════════════ CANH pin 7
                        │                              │
                       120 Ω                          120 Ω
                        │                              │
                   pin 6 CANL ═══════════════════ CANL pin 6
```

The 120 Ω resistors go **across CANH and CANL**, one at each physical end of the bus, not in series with either wire. Twist CANH and CANL together. Join the grounds of both nodes; keep the nodes' 5 V and 3.3 V rails separate. If using transceiver modules instead of bare chips, check their labels and schematics for supply voltage, STBY, onboard termination and existing capacitors; do not add extra termination if the module already provides it.

### Before applying power

1. Check each chip's orientation and all eight pin connections, especially 5 V to VDD and 3.3 V to VIO.
2. Check that each node's STBY and VSS are connected to ground, and that the two grounds are connected together.
3. With both nodes unpowered, measure between CANH and CANL: two 120 Ω terminations in parallel should read approximately 60 Ω.
4. Check for unintended shorts between 5 V, 3.3 V and GND. Confirm that the two nodes' supply rails are not joined together.
5. Power both nodes and verify the local 5 V and 3.3 V supplies before running the firmware.

## Build and run

Install CMake, Ninja and the ARM GNU toolchain. The build expects the NCP checkout at `../ncp`; set `-DNCP_ROOT=/path/to/ncp` if it is elsewhere. Build a sender and a receiver in separate directories:

```sh
cmake --preset Debug -B build/sender -DNCP_DEMO_RECEIVER=OFF
cmake --build build/sender
cmake --preset Debug -B build/receiver -DNCP_DEMO_RECEIVER=ON
cmake --build build/receiver
```

Flash the resulting `stm32G4_test.elf` to each respective board. Start the receiver and sender with the bus connected. The sender submits `HI HELLO HOW ARE YOU DOING 123` once per second. In a debugger, inspect `ncp_sender_last_status` on the sender and `ncp_received_count`, `ncp_received_size`, and `ncp_received_data` on the receiver. A successful send status only means local submission, not application receipt. There is no UART output. The demo runs in a bare-metal loop; the generated RTOS setup is not started.

FDCAN1 uses a 16 MHz clock and 500 kbit/s nominal rate (prescaler 2, segments 13 and 2, 87.5% sample point). NCP sends 64-byte CAN FD frames with BRS **off**, standard CAN ID `0x321`, source node/port 1/10 and destination node/port 2/20. NCP configures the filter and starts FDCAN. A second active CAN FD node is needed to acknowledge frames. The H7 reference bench's raw benchmark frames and BRS configuration do not implement this NCP protocol; use compatible NCP firmware on a peer and match the nominal rate and framing. After CubeMX regeneration, verify these settings and the user code in `main.c`.
