"""Turns the case upright beside the tank, for the cutaway picture in the README.

    python hang_case.py model.json model_on_tank.json

In the 3D model the case lies flat, as it is printed. In use it hangs beside the
tank with its lid to the front and its cables leaving downward. picture.json
describes both pictures: draw the exploded one from model.json, and the cutaway
from model_on_tank.json (change "model" in picture.json for it).
"""
import json
import sys

CASE = {"case", "lid", "pack", "cover", "cell", "charger", "radio", "buzzer"}
AT = (-128, -42, 118)  # where the case's own zero point goes, in mm

model = json.load(open(sys.argv[1], encoding="utf-8"))
for body in model["bodies"]:
    if body["id"].split("#", 1)[1] in CASE:
        m = body["matrix"]  # column by column
        for c in range(0, 16, 4):
            x, y, z, w = m[c:c + 4]
            m[c:c + 3] = [-x + AT[0] * w, -z + AT[1] * w, -y + AT[2] * w]
json.dump(model, open(sys.argv[2], "w", encoding="utf-8"))
