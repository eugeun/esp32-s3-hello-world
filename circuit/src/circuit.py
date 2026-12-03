# schemdraw's type hints make .at() return the base Element, whose up()/down()/... take no
# length argument, although the real classes accept one. Silence that false positive.
# pyright: reportCallIssue=false
from pathlib import Path

import schemdraw
import schemdraw.elements as elm

# Output goes to ../assets/lamp.png, regardless of the current directory
OUTPUT = Path(__file__).resolve().parent.parent / 'assets' / 'lamp.png'
OUTPUT.parent.mkdir(exist_ok=True)

left_names  = ['3.3V','EN','4','5','6','7','15','16','17','18','8','3','46','9','10','11','12','13','14','5V']
right_names = ['TX','RX','1','2','42','41','40','39','38','37','36','35','0','45','48','47','21','20','19','GND']

# Schemdraw places left/right pins bottom-to-top, so reverse to read top-to-bottom
pins  = [elm.IcPin(name=n, side='left',  anchorname=f'L{n}') for n in reversed(left_names)]
pwm_pins = {'40', '39', '38'}                    # shown with a tilde: pin is in PWM mode
pins += [elm.IcPin(name=rf'$\widetilde{{{n}}}$' if n in pwm_pins else n, side='right', anchorname=f'R{n}')
         for n in reversed(right_names)]
pins += [elm.IcPin(name='', side='top', anchorname='T5V'),
         elm.IcPin(name='', side='top', anchorname='TEXT'),
         elm.IcPin(name='GND', side='bottom', anchorname='BGND')]

with schemdraw.Drawing(file=str(OUTPUT), dpi=130, show=False):
    esp = elm.Ic(pins=pins, pinspacing=0.6, size=(8, 12.6), leadlen=0.8, lblsize=11,
                 label='ESP32-S3 WROOM\nGPIO Extension')

    # top pin names set by hand: the pins sit too close together for in-body labels
    elm.Label().at((esp.T5V.x - 0.45, esp.T5V.y - 1.1)).label('5V')
    elm.Label().at((esp.TEXT.x + 0.7, esp.TEXT.y - 1.1)).label('EXT-3.3V')

    # --- power / ground of the module ---
    elm.Line().at(esp.TEXT).up(0.8)
    elm.Vdd().label('3.3V')
    elm.Line().at(esp.BGND).down(0.8)
    elm.Ground()

    # --- right: common-anode RGB LED, each cathode -> 220Ω -> GPIO ---
    x0 = esp.R40.x + 2.5
    dx = 2.8
    res_end = esp.R40.y + 1.0                    # resistor bottoms, above the GPIO wires
    top = res_end + 2.2 + 1.8                    # LED anode row
    channels = [('R', 'R3', 'R40', 'red'), ('G', 'R2', 'R39', 'green'), ('B', 'R1', 'R38', 'blue')]

    elm.Line().at((x0, top)).tox(x0 + 2 * dx)    # shared anode bus
    elm.Line().at((x0 + dx, top)).up(0.8)
    elm.Vdd().label('3.3V')

    for i, (colour, ref, pin, led_color) in enumerate(channels):
        x = x0 + i * dx
        elm.LED().at((x, top)).down(1.8).color(led_color).label(colour, loc='left')
        r = elm.Resistor().down(2.2).label(f'{ref}\n220Ω', loc='bottom', ofst=(0.05, 0.5))
        elm.Line().at(getattr(esp, pin)).tox(x)
        elm.Line().toy(r.end.y)