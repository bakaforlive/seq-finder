# seq-finder
A maximum length sequence of various character types finder.

## Usage
```bash
./seq_finder {character type}  < {text file}
```
or
```bash
./seq_finder {character type}
{your input here}
```
To end your input from keyboard, press Ctrl+D.

### Example of usage
```bash
# ./seq_finder numbers
Hello, 555,3512 and 5223 World.
3512 5223
```

## Build
To build numseq-finder, you need to install:
1. gcc, clang or other C Compiler;
2. make.

```bash
# Arch Linux
sudo pacman -S --needed gcc make
```

Or you can install [gcc](https://gcc.gnu.org/releases.html#download) and [make](https://www.gnu.org/software/make/#download) manually.

```bash
git clone https://github.com/bakaforlive/seq-finder.git
cd seq-finder
make
```

## Arguments
Character types:
*   numbers
*   letters
*   capital-letters
*   lowercase-letters

Documentation:
*   --help

## Contributing
PRs and issues are welcome. Fork the repo, create a branch, and submit a pull request.
