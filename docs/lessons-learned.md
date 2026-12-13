# Lessons learned – what went wrong

🇵🇱 [Wersja polska](lessons-learned.pl.md)

The thesis was defended, but neither model managed to stand up on its own, and the gyroscope model never got
through dynamic tests. Looking back, most of the reasons are my own design mistakes, not physical limits of
the methods. They are listed here openly, so nobody has to repeat them, and they double as the
[roadmap](roadmap.md).

## 1. The reaction-wheel motor was starved: 7.4 V instead of 12 V

The Nidec 24H is a **12 V** motor. I powered the whole vehicle from a **2S LiPo (7.4 V nominal)**.
For a BLDC motor, no-load speed and stall torque scale roughly with voltage, and the available power with
its square:

| Quantity | Scales with | 7.4 V vs 12 V |
|---|---|---|
| No-load speed | U | ≈ 62 % (≈ 3600 rpm instead of ≈ 5900 rpm) |
| Stall torque | U | ≈ 62 % |
| Max. mechanical power | U² | ≈ 38 % |
| Energy stored in the wheel, ½·I·ω² (it is what lifts the vehicle when the wheel is braked) | ω² | ≈ 38 % |

Under load the 2S pack sags even further. In the thesis (chapter 5) I wrote that the limiting factor was the
**"insufficient power of the motor"**. That is wrong: the motor was fine, it just got too little voltage.
The self-righting test reached only ~6°.

**Fix:** 3S LiPo (11.1 V nominal). ESCs (2–3S), A2212 motors and the MP1584 converter accept it, **but** see
point 2 first, and check the maximum voltage of your Nidec variant (a full 3S pack is 12.6 V).
*Status: hypothesis, not yet re-tested.*

## 2. The servos sat on the battery rail

According to the wiring diagram, the MG995 servos are powered straight from the battery (behind the INA226
shunt), not from the 5 V converter. MG995 is specified for **4.8–7.2 V**; a full 2S pack gives **8.4 V**.
They survived, but they ran outside their spec all the time, and on 3S they would burn.

**Fix:** a separate 5–6 V BEC for the servos.

## 3. Unbalanced flywheels killed the gyroscope model

The two steel flywheels (Ø50 mm, 120 g, up to ~15 000 rpm on A2212 motors) were mounted by hand and
**glued on with silicone**. The imbalance produced strong vibration, which flooded the MPU6050 readings.
I tried to fix the symptom: foam, silicone and soft pads under the sensor, moving average, complementary
filter, low-pass filters. Nothing really helped, because the source of the noise was mechanical.
As a result the gyroscope model was only tested statically.

**Fix:** balanced flywheels with a rigid, concentric mount on the shaft, balanced as an assembly; then the
IMU mounting and the MPU6050's on-chip digital low-pass filter, with filter settings chosen from a measured
vibration spectrum rather than by trial and error.

## 4. Too little inertia in the reaction wheel

The reaction wheel is a printed PLA disc weighted with **12 × M4 bolts and nuts**. That is cheap and easy to
tune, but the moment of inertia (and the energy the wheel can store) stays small. Together with point 1,
that is why the self-righting attempt reached only ~6°.

**Fix:** a heavier rim at a larger radius (steel or brass ring, or more mass on the circumference), so the
mass sits as far from the axis as the frame allows.

## 5. A slow servo for the gimbal

Self-righting with the gyroscope means flipping the spinning flywheels from +90° to −90° as fast as
possible. The MG995 (0.15 s/60°, ~11 kg·cm) is a steering servo, not a fast actuator. The gyroscope model
reached ~13°, more than the reaction wheel, but still far from upright.

**Fix:** a faster, stronger digital servo or a geared motor with an encoder for the gimbal.

## 6. Errata in the thesis text

- Section 3.8 says the power and logic circuits are **galvanically isolated**. They are not. The MP1584 is a
  non-isolated buck converter and everything shares one ground.
- Several values in the results table (chapter 4) for the gyroscope model are approximate, because the
  dynamic tests could not be done (this is stated in the thesis, but worth repeating).

## 7. Software leftovers (fixed in this repository)

- Wi-Fi and MQTT credentials were hard-coded in `utils.h`. They are now in a git-ignored `secrets.h`.
- The vehicle type was switched by commenting out a `#define`. There are now two PlatformIO environments,
  `gyro` and `reaction_wheel`.
- The unit tests in `firmware/test` come from an earlier project and are not built (roadmap).

## What did work

- The **reaction wheel** stabilized the vehicle at standstill and while driving straight and in curves:
  ≈ 300 ms back to neutral after a push, ≈ 1.2° average tilt while driving, ≈ 0.9 W average power.
- FreeRTOS tasks + queues + live PID tuning over MQTT made tuning on the real model quick.
- One common 3D-printed platform for both stabilizers made the comparison fair.
