#!/usr/bin/env python
import tkinter
import subprocess

root = tkinter.Tk()

squares = [[ None for j in range(10)] for i in range(10)]
# Create a 10x10 grid of squares

canvas = tkinter.Canvas(root, width=500, height=500)
canvas.pack()

for i in range(10):
    for j in range(10):
        square = canvas.create_rectangle(j*50, i*50, (j+1)*50, (i+1)*50, fill='white', outline="black")
        squares[i][j] = square

selected = []
blocked = []
line = 0

def call_marching_binary():
    global selected
    # Replace 'path_to_marching_binary' with the actual path to your marching binary
    marching_binary_path = './marching'
    
    # Calculate the coordinates of the selected squares with bottom left origin
    x1, y1 = selected[0]
    x2, y2 = selected[1]
    x1, y1 = x1, 9 - y1
    x2, y2 = x2, 9 - y2

    # Create a list of arguments to pass to the marching binary
    args = [x1, y1, x2, y2, *blocked]

    # Call the marching binary with args and capture its output
    output = subprocess.check_output([marching_binary_path, *map(str, args)])

    # Convert the output to a list of tuples
    output = output.decode('utf-8').split('\n')
    output = [tuple(map(int, x.split())) for x in output if x]


    # Convert the output coordinates to top left origin
    output = [(i, 9 - j) for (i, j) in output]

    for (i,j) in output:
        if (i,j) != selected[0]:
            canvas.itemconfig(squares[j][i], fill='yellow')

def clear_screen():
    global selected, blocked
    for i in squares:
        for j in i:
            canvas.itemconfig(j, fill='white')
    
    canvas.delete(line)
    selected = []
    blocked = []

def block_square(event):
    global blocked
    x = event.x // 50
    y = event.y // 50
    blocked.append(x)
    blocked.append(9 - y)
    canvas.itemconfig(squares[y][x], fill='black')

def calculate_fov():
    global selected
    if len(selected) != 1:
        return

    # Replace 'path_to_marching_binary' with the actual path to your marching binary
    marching_binary_path = './fov'
    
    # Calculate the coordinates of the selected squares with bottom left origin
    x1, y1 = selected[0]
    x1, y1 = x1, 9 - y1

    # Create a list of arguments to pass to the marching binary
    args = [x1, y1, *blocked]

    # Call the marching binary with args and capture its output
    output = subprocess.check_output([marching_binary_path, *map(str, args)])

    # Convert the output to a list of tuples
    output = output.decode('utf-8').split('\n')
    output = [tuple(map(int, x.split())) for x in output if x]


    # Convert the output coordinates to top left origin
    output = [(i, 9 - j) for (i, j) in output]

    for (i,j) in output:
        if (i,j) != selected[0]:
            if i < 10 and i >= 0 and j < 10 and j >= 0:
                canvas.itemconfig(squares[j][i], fill='yellow')

def select_square(event):
    global selected, line, blocked
    x = event.x // 50
    y = event.y // 50
    if len(selected) == 2:
        clear_screen()

    selected.append((x, y))
    canvas.itemconfig(squares[y][x], fill='red')
    if len(selected) == 2:
        line = canvas.create_line(selected[0][0]*50+25, selected[0][1]*50+25, selected[1][0]*50+25, selected[1][1]*50+25, fill='black')
        call_marching_binary()

canvas.bind('<Button-1>', select_square)
canvas.bind('<Button-3>', block_square)

button = tkinter.Button(root, text="Calculate FOV", command=calculate_fov)
button.pack()
button2 = tkinter.Button(root, text="Clear", command=clear_screen)
button2.pack()

root.mainloop()
