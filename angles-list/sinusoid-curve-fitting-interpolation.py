import numpy as np

#test
#hello this is lawrence
#hello jude
#push test

N = 100
x = np.linspace(0, 2*np.pi, N)

def hip(x):
    return 19.2779 * np.sin(1.08058*x + 1.08977 + 8.95779)

def knee(x):
    return 17.2971 * np.sin(1.12357*x + 11.7422 + 21.8457)

hipLeft  = 90 + hip(x)
kneeLeft = 90 + knee(x)

hipLeft  = np.clip(hipLeft,  0, 180)
kneeLeft = np.clip(kneeLeft, 0, 180)

shift = N // 2
hipRight  = np.roll(hipLeft,  shift)
kneeRight = np.roll(kneeLeft, shift)

def print_array(name, arr):
    print(f"float {name}[{len(arr)}] = {{")
    for i in range(0, len(arr), 10):
        chunk = arr[i:i+10]
        print("  " + ", ".join(f"{v:.2f}" for v in chunk) + ",")
    print("};\n")

print_array("hipLeft",  hipLeft)
print_array("kneeLeft", kneeLeft)
print_array("hipRight", hipRight)
print_array("kneeRight",kneeRight)
