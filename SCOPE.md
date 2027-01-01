# Scope of this repository

`rocket-flight-computer` is a **passive** flight computer framework for model rockets: it senses, estimates, detects flight phases, logs and reports. It never commands anything that changes the rocket's flight.

Check every pull request against this file. If a change is not clearly in scope, it does not go in this repository.

## In scope

- Sensor drivers: barometers, accelerometers (including high-g), gyroscopes, magnetometers, GPS receivers, battery monitoring.
- State estimation for **recording and reporting**: altitude, vertical velocity, sensor biases, attitude for logging.
- Flight-phase detection that **reports** events (pad, boost, coast, apogee, descent, landed).
- Data logging: record formats, flash storage, pre-launch buffers, power-loss tolerance.
- Downlink-only telemetry (for example LoRa), and GPS position for recovery.
- Ground tools: download, decode, plotting, comparison with simulation.
- Test infrastructure: host tests, recorded/simulated flight profiles, hardware-in-the-loop playback of sensor data.
- Status indication on the board: buzzer, LEDs, pad checks.
- The public extension points described in the project documentation (read-only subscriptions to data channels and logging of module records).

## Out of scope (never in this repository)

- Guidance, or navigation used to steer toward a target, trajectory or commanded path.
- Flight control of any kind: thrust vector control, fin or canard control, roll control, reaction control, active stabilization, closed-loop attitude control.
- Actuator outputs, servo drivers used for flight surfaces, or any interface, stub, placeholder or documentation intended for them.
- Pyrotechnic, deployment, staging or ignition outputs.
- Features specific to high-power rocketry.
- Names, references, links or documentation describing private or external modules.

## If in doubt

Leave it out, keep the work outside this repository, and get qualified advice. Nothing here is legal advice.
