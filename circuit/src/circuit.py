# schemdraw's type hints make .at() return the base Element, whose up()/down()/... take no
# length argument, although the real classes accept one. Silence that false positive.
# pyright: reportCallIssue=false
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

# Output goes to ../assets/circuit.png, regardless of the current directory
OUTPUT = Path(__file__).resolve().parent.parent / 'assets' / 'circuit.png'
OUTPUT.parent.mkdir(exist_ok=True)

left_names  = ['3.3V','EN','4','5','6','7','15','16','17','18','8','3','46','9','10','11','12','13','14','5V']
right_names = ['TX','RX','1','2','42','41','40','39','38','37','36','35','0','45','48','47','21','20','19','GND']

# Schemdraw places left/right pins bottom-to-top, so reverse to read top-to-bottom
pins  = [elm.IcPin(name=n, side='left',  anchorname=f'L{n}') for n in reversed(left_names)]
pins += [elm.IcPin(name=n, side='right', anchorname=f'R{n}') for n in reversed(right_names)]
pins += [elm.IcPin(name='', side='top', anchorname='T5V'),
         elm.IcPin(name='', side='top', anchorname='TEXT'),
         elm.IcPin(name='GND', side='bottom', anchorname='BGND')]

with schemdraw.Drawing(file=str(OUTPUT), dpi=130, show=False):
    esp = elm.Ic(pins=pins, pinspacing=0.6, size=(8, 12.6), leadlen=0.8, lblsize=11,
                 label='ESP32-S3 WROOM\nGPIO Extension')

    # top pin names set by hand: the pins sit too close together for in-body labels
    elm.Label().at((esp.T5V.x - 0.45, esp.T5V.y - 1.1)).label('5V')
    elm.Label().at((esp.TEXT.x + 0.7, esp.TEXT.y - 1.1)).label('EXT-3.3V')

    # --- power / ground of the board ---
    elm.Line().at(esp.T5V).up(0.8)
    elm.Vdd().label('5V')
    elm.Line().at(esp.BGND).down(0.8)
    elm.Ground()

    # --- right: GPIO48 -> data input of the Freenove 8 RGB LED module ---
    # The two ends are tied together by the net label "GPIO48", as in the Freenove schematic.
    elm.Line().at(esp.R48).right(0.6)
    elm.Label().label('GPIO48', loc='right', halign='left')

    # Module pins, listed bottom-to-top: GND, VCC, IN, OUT (OUT is for chaining more modules)
    strip_pins = [elm.IcPin(name=n, side='right', anchorname=n) for n in ('GND', 'VCC', 'IN', 'OUT')]
    strip = elm.Ic(pins=strip_pins, pinspacing=0.8, size=(3.4, 3.8), leadlen=0.8, lblsize=10
                   ).at((esp.R48.x + 3.5, esp.R48.y - 5.0))

    elm.Label().at((strip.IN.x - 1.7, strip.OUT.y + 1.1)).label('Freenove 8 RGB LED\n(8x WS2812)')

    # data in: same net label as on the ESP32 side
    elm.Line().at(strip.IN).right(0.6)
    elm.Label().label('GPIO48', loc='right', halign='left')

    # OUT is not connected (it would go to the IN of the next module in a chain)
    elm.Line().at(strip.OUT).right(0.6)
    elm.Dot(open=True)

    # power: 5V (the 8 LEDs can draw a lot of current, so never feed them from 3.3V)
    elm.Line().at(strip.VCC).right(2.6)
    elm.Line().up(2.4)
    elm.Vdd().label('5V')

    elm.Line().at(strip.GND).right(0.6)
    elm.Line().down(0.6)
    elm.Ground()
