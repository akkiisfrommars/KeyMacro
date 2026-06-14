# Keyboard Input Sequencer

Automate complex keyboard input sequences for repetitive tasks. Define macros for key presses and delays, then execute them with a single command. This tool streamlines your workflow by allowing you to record and replay intricate typing patterns.

## Features

*   Define custom key sequences and macros.
*   Save and load macro configurations.
*   Execute sequences with a simple command-line interface.

## Setup

No external dependencies to install for this C project. Ensure you have a C compiler (like GCC) installed.

To build the project, navigate to the project directory in your terminal and run:

```bash
make
```

## Usage

To execute a defined macro, use the following command structure:

```bash
./kbis <macro_name>
```

For example, to execute a macro named `type_hello`:

```bash
./kbis type_hello
```

## License

This project is licensed under the MIT License.
