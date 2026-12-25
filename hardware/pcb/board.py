"""Motion sensor board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("motion_sensor", "Motion sensor board",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .3), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32.4, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in motion_sensor.ino: D7 motion module (HIGH = motion). D0 and D6 are free."])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0=None, d6=None, d7="MOTION")
b.battery(plug=(-29.0, 48.0), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
# The module itself sits in the lid's tube above x -14, y 56.2, so only flat parts go under it
B = "Motion module (AM312), with a filtered 3.3 V supply"
b.jst("J2", "XH", 3, "MOTION", {1: "MOTION_V", 2: "MOTION", 3: "GND"}, (-29.0, 66.3), 0, {1: "V+", 2: "OUT", 3: "G"}, B)
b.res("R2", "1k", {1: "+3V3", 2: "MOTION_V"}, (-14.5, 62.0), 0, block=B)
b.add("C3", "Device:C_Polarized", "Capacitor_THT:CP_Radial_D5.0mm_P2.00mm", "100uF", {1: "MOTION_V", 2: "GND"}, (-28.6, 56.6), 0, "100 uF 10 V, 5 x 11 mm, 2 mm pitch", "Electrolytic capacitor 100 uF, 10 V or more, 5 x 11 mm", B, {1: "+"})
b.res("R3", "100k", {1: "MOTION", 2: "GND"}, (-14.5, 52.0), 0, block=B)
run(b)
