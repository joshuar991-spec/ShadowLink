# Shadowlink CLI - Real-World Usage Preview

## Overview
This document shows realistic examples of how the Shadowlink CLI would be used in real-world mesh network scenarios.

---

## Scenario 1: Single Node Setup and Testing

### Initial Startup
```
C:\> .\build\shadowlink_cli.exe

Shadowlink CLI (DESKTOP_BUILD)
Type 'help' for commands.
Shadowlink CLI commands:
  help                 - show this help
  shadows              - list shadows
  add_shadow <id> <quality> - add shadow with link quality (float)
  remove_shadow <id>   - remove shadow
  send <dest> <payload> - enqueue payload to dest
  receive              - poll for received radio packet and handle it
  process              - process transmission queue
  heartbeat            - send heartbeat
  time                 - show time (ms) from TimeProvider
  paths                - show cached paths
  exit|quit            - exit CLI

> time
Now (ms): 1701518423567

> shadows
Shadows (0):

> add_shadow RELAY-01 0.85
Added shadow: RELAY-01 quality=0.85

> add_shadow RELAY-02 0.92
Added shadow: RELAY-02 quality=0.92

> shadows
Shadows (2):
  RELAY-01
  RELAY-02

> send RELAY-01 Hello from CLI_Node
Enqueued packet to RELAY-01 with id PKT_1701518423567_0

> process
Processed queue.

> heartbeat
Heartbeat sent.

> exit
Exiting...
```

---

## Scenario 2: Multi-Hop Network Communication

### Node A (CLI_Node) sending to distant Node C via relay
```
> shadows
Shadows (3):
  RELAY-01
  RELAY-02
  BASE-STATION

> send BASE-STATION Emergency: Low battery at remote sensor
Enqueued packet to BASE-STATION with id PKT_1701518500123_5

> process
Processed queue.

> paths
Path cache entries: 1
  BASE-STATION : RELAY-01,RELAY-02, (ts=1701518450000)

> time
Now (ms): 1701518500567
```

---

## Scenario 3: Real-Time Network Monitoring

### Monitoring incoming packets and network health
```
> shadows
Shadows (4):
  SENSOR-01
  SENSOR-02
  GATEWAY-A
  GATEWAY-B

> receive
No packet available.

> receive
Received: PKT_1701518600100_12|SENSOR-01|CLI_Node|Temperature: 23.5C|sig123|DIRECT|STANDARD|5|1|SENSOR-01

> receive
Received: PKT_1701518600150_13|SENSOR-02|CLI_Node|Humidity: 65%|sig456|DIRECT|STANDARD|5|2|SENSOR-02

> process
Processed queue.

> check_timeouts
Checked timeouts.

> shadows
Shadows (4):
  SENSOR-01
  SENSOR-02
  GATEWAY-A
  GATEWAY-B

> heartbeat
Heartbeat sent.
```

---

## Scenario 4: Emergency Communication

### Field operator sending critical alert through mesh
```
> shadows
Shadows (2):
  FIELD-RELAY-01
  FIELD-RELAY-02

> send COMMAND-CENTER EMERGENCY: Medical assistance needed at Grid-45B
Enqueued packet to COMMAND-CENTER with id PKT_1701518700234_20

> process
Processed queue.

> send COMMAND-CENTER STATUS: 3 personnel, coordinates 34.052,-118.243
Enqueued packet to COMMAND-CENTER with id PKT_1701518700567_21

> process
Processed queue.

> paths
Path cache entries: 1
  COMMAND-CENTER : FIELD-RELAY-01,FIELD-RELAY-02,BASE-STATION, (ts=1701518680000)

> check_timeouts
Checked timeouts.
```

---

## Scenario 5: IoT Sensor Network Management

### Base station collecting sensor data
```
> shadows
Shadows (8):
  TEMP-SENSOR-01
  TEMP-SENSOR-02
  TEMP-SENSOR-03
  HUMIDITY-SENSOR-01
  HUMIDITY-SENSOR-02
  PRESSURE-SENSOR-01
  CO2-SENSOR-01
  CO2-SENSOR-02

> receive
Received: PKT_1701518800100_30|TEMP-SENSOR-01|CLI_Node|22.3C|sig789|DIRECT|STANDARD|5|10|TEMP-SENSOR-01

> receive
Received: PKT_1701518800200_31|HUMIDITY-SENSOR-01|CLI_Node|58%|sig790|DIRECT|STANDARD|5|11|HUMIDITY-SENSOR-01

> receive
Received: PKT_1701518800300_32|CO2-SENSOR-01|CLI_Node|420ppm|sig791|DIRECT|STANDARD|5|12|CO2-SENSOR-01

> process
Processed queue.

> time
Now (ms): 1701518800567

> send TEMP-SENSOR-01 ACK
Enqueued packet to TEMP-SENSOR-01 with id PKT_1701518800600_33

> process
Processed queue.
```

---

## Scenario 6: Network Diagnostics and Troubleshooting

### Checking network health and connectivity
```
> shadows
Shadows (3):
  NODE-A
  NODE-B
  NODE-C

> check_timeouts
Checked timeouts.

> shadows
Shadows (2):
  NODE-A
  NODE-B

[Note: NODE-C was removed due to timeout - no heartbeat received]

> add_shadow NODE-D 0.78
Added shadow: NODE-D quality=0.78

> send NODE-D PING
Enqueued packet to NODE-D with id PKT_1701518900123_40

> process
Processed queue.

> receive
No packet available.

> time
Now (ms): 1701518900567

> paths
Path cache entries: 2
  NODE-A : NODE-A, (ts=1701518880000)
  NODE-B : NODE-B, (ts=1701518885000)

> heartbeat
Heartbeat sent.
```

---

## Scenario 7: Automated Script Mode (Batch Operations)

### Running a batch of commands from a file
```
C:\> type commands.txt
add_shadow RELAY-01 0.9
add_shadow RELAY-02 0.85
shadows
send RELAY-01 System startup complete
send RELAY-02 System startup complete
process
heartbeat
time
exit

C:\> type commands.txt | .\build\shadowlink_cli.exe

Shadowlink CLI (DESKTOP_BUILD)
Type 'help' for commands.
[...help output...]

> Added shadow: RELAY-01 quality=0.9
> Added shadow: RELAY-02 quality=0.85
> Shadows (2):
  RELAY-01
  RELAY-02
> Enqueued packet to RELAY-01 with id PKT_1701519000100_50
> Enqueued packet to RELAY-02 with id PKT_1701519000150_51
> Processed queue.
> Heartbeat sent.
> Now (ms): 1701519000567
> Exiting...
```

---

## Scenario 8: Disaster Recovery Communication

### Setting up ad-hoc mesh for emergency responders
```
> shadows
Shadows (0):

> add_shadow RESPONDER-02 0.88
Added shadow: RESPONDER-02 quality=0.88

> add_shadow RESPONDER-03 0.75
Added shadow: RESPONDER-03 quality=0.75

> add_shadow MOBILE-UNIT-01 0.82
Added shadow: MOBILE-UNIT-01 quality=0.82

> shadows
Shadows (3):
  RESPONDER-02
  RESPONDER-03
  MOBILE-UNIT-01

> send BROADCAST All units: Rendezvous at checkpoint Alpha
Enqueued packet to BROADCAST with id PKT_1701519100234_60

> process
Processed queue.

> heartbeat
Heartbeat sent.

> send MOBILE-UNIT-01 Request status update
Enqueued packet to MOBILE-UNIT-01 with id PKT_1701519100567_61

> process
Processed queue.

> receive
Received: PKT_1701519100600_62|MOBILE-UNIT-01|CLI_Node|Status: En route to Alpha, ETA 10 min|sig999|DIRECT|EMERGENCY|5|1|MOBILE-UNIT-01

> check_timeouts
Checked timeouts.
```

---

## Scenario 9: Long-Running Session with Periodic Tasks

### Simulating a node running continuous operations
```
> shadows
Shadows (5):
  SENSOR-CLUSTER-A
  SENSOR-CLUSTER-B
  GATEWAY-MAIN
  GATEWAY-BACKUP
  RELAY-CENTRAL

> time
Now (ms): 1701519200000

[Operator performs periodic checks every 30 seconds]

> receive
No packet available.

> check_timeouts
Checked timeouts.

> heartbeat
Heartbeat sent.

> time
Now (ms): 1701519230000

> receive
Received: PKT_1701519230100_70|SENSOR-CLUSTER-A|CLI_Node|Data batch: 15 readings|sig1001|DIRECT|STANDARD|5|20|SENSOR-CLUSTER-A

> process
Processed queue.

> time
Now (ms): 1701519260000

> heartbeat
Heartbeat sent.

> shadows
Shadows (5):
  SENSOR-CLUSTER-A
  SENSOR-CLUSTER-B
  GATEWAY-MAIN
  GATEWAY-BACKUP
  RELAY-CENTRAL

> paths
Path cache entries: 3
  SENSOR-CLUSTER-A : SENSOR-CLUSTER-A, (ts=1701519230100)
  GATEWAY-MAIN : RELAY-CENTRAL,GATEWAY-MAIN, (ts=1701519200000)
  GATEWAY-BACKUP : RELAY-CENTRAL,GATEWAY-BACKUP, (ts=1701519205000)
```

---

## Scenario 10: Testing and Simulation

### Developer testing packet routing logic
```
> shadows
Shadows (0):

> add_shadow TEST-NODE-01 1.0
Added shadow: TEST-NODE-01 quality=1

> add_shadow TEST-NODE-02 0.5
Added shadow: TEST-NODE-02 quality=0.5

> add_shadow TEST-NODE-03 0.3
Added shadow: TEST-NODE-03 quality=0.3

> shadows
Shadows (3):
  TEST-NODE-01
  TEST-NODE-02
  TEST-NODE-03

> send TEST-NODE-01 Test message 1
Enqueued packet to TEST-NODE-01 with id PKT_1701519300100_80

> send TEST-NODE-02 Test message 2
Enqueued packet to TEST-NODE-02 with id PKT_1701519300150_81

> send TEST-NODE-03 Test message 3
Enqueued packet to TEST-NODE-03 with id PKT_1701519300200_82

> process
Processed queue.

> remove_shadow TEST-NODE-03
Removed shadow: TEST-NODE-03

> shadows
Shadows (2):
  TEST-NODE-01
  TEST-NODE-02

> time
Now (ms): 1701519300567

> exit
Exiting...
```

---

## UI Improvement Ideas for Production

### 1. **Colored Output** (if terminal supports ANSI)
```
> shadows
Shadows (3):
  [GREEN]RELAY-01[RESET] (quality: 0.85, last seen: 5s ago)
  [GREEN]RELAY-02[RESET] (quality: 0.92, last seen: 3s ago)
  [YELLOW]RELAY-03[RESET] (quality: 0.45, last seen: 25s ago)
```

### 2. **Status Dashboard** (continuous update mode)
```
> status

╔══════════════════════════════════════════════════════════╗
║           Shadowlink Node: CLI_Node                      ║
╠══════════════════════════════════════════════════════════╣
║ Uptime: 01:23:45          Time: 1701519400567           ║
║ Shadows: 3                Queue: 2 packets              ║
║ Paths cached: 5           Pending ACKs: 1               ║
╠══════════════════════════════════════════════════════════╣
║ Active Shadows:                                          ║
║   • RELAY-01 [●] 0.85  Last: 2s                         ║
║   • RELAY-02 [●] 0.92  Last: 5s                         ║
║   • BASE-STN [●] 0.78  Last: 8s                         ║
╠══════════════════════════════════════════════════════════╣
║ Recent Activity:                                         ║
║   [12:45:20] Sent packet to RELAY-01                    ║
║   [12:45:18] Heartbeat sent                             ║
║   [12:45:15] Received from RELAY-02                     ║
╚══════════════════════════════════════════════════════════╝

Press Ctrl+C to return to command prompt
```

### 3. **Interactive Menu System** (alternative to command-line)
```
╔══════════════════════════════════════════╗
║      Shadowlink Node Manager             ║
╠══════════════════════════════════════════╣
║  [1] View Shadows                        ║
║  [2] Add Shadow                          ║
║  [3] Send Message                        ║
║  [4] Check Incoming Packets              ║
║  [5] View Network Paths                  ║
║  [6] Send Heartbeat                      ║
║  [7] System Status                       ║
║  [8] Network Diagnostics                 ║
║  [Q] Quit                                ║
╚══════════════════════════════════════════╝

Select option: _
```

### 4. **Live Network Graph** (ASCII art visualization)
```
> visualize

    [CLI_Node]
       /  |  \
      /   |   \
     /    |    \
[RELAY-01][RELAY-02][BASE-STN]
    |        |         |
    |        |         |
[SENSOR-A][SENSOR-B][GATEWAY]
           / \
          /   \
    [NODE-X] [NODE-Y]

Legend: [GREEN●] Active  [YELLOW●] Weak  [RED●] Timeout
Quality: ━━━ High  ╌╌╌ Medium  ··· Low
```

---

## Summary

The current CLI provides a solid **minimal viable interface** for:
- ✅ Manual testing and development
- ✅ Debugging network behavior
- ✅ Scripted automation via piped commands
- ✅ Quick prototyping and experimentation

For **production deployments**, consider enhancing with:
- 📊 Real-time status dashboard
- 🎨 Color-coded output for better visibility
- 📈 Network health metrics and alerts
- 🔄 Auto-refresh mode for monitoring
- 📝 Command history and auto-completion
- 🖥️ TUI (Text User Interface) with ncurses/ftxui
- 🌐 Web dashboard for remote monitoring

The CLI shown here mirrors real-world mesh network operations where nodes communicate asynchronously, routes are learned dynamically, and operators need visibility into network state for troubleshooting and management.
