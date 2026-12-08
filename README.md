# Advent of Code 2022 in C

## Prereq

### Scripts

define the following scripts in `.bashrc` (they can be renamed to anything)
```bash
comp() {
    # Check if exactly one argument is provided
    if [ "$#" -ne 1 ]; then
        echo "Usage: compile <subdirectory_name>"
        return 1
    fi

    # Check if the directory actually exists
    if [ ! -d "_$1" ]; then
        echo "Error: Directory '$1' does not exist."
        return 1
    fi

    # Check if there are actually .c files in that directory to avoid expansion errors
    if ! ls "_$1"/*.c &>/dev/null; then
        echo "Error: No .c files found in '$1/'"
        return 1
    fi

    # Run the compilation command
    gcc "_$1"/*.c main.c -g -Wall -o "run/$1"
}

mkday() {
    if [ -z "$1" ]; then
        echo "Usage: mkday <number>"
        return 1
    fi

	mkdir "_day$1"
	cd "_day$1"
	touch "day$1.c"
    touch "day$1.txt"
    touch "day$1_test.txt"
	cat "../day_template.txt" > "day$1.c"
    sed -i "s/return \"x\"/return \"$1\"/" day$1.c
    cd ".."
}
```

### File Structure

For each day:
```
_dayX/
   dayX.c
   dayX.txt        # your data file
   dayX_test.txt   # sample data file
```
made with: `$ mkday X`

And a `run/` directory must exist.

## Running

First, compile:
```bash
comp day1
```

Then, run:
```bash
./run/day1        # prob 1&2 on data
./run/day1 2 -t   # prob 2 on test data
```
The most recent result will be copied to the Windows clipboard

To run all days:
```bash
run-parts run
```