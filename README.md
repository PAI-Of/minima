# Minima v26

## About
Minima is a vm compiled programming language written in C++.
Minima's aim is to provide compiled speed at interpreted language's simplicity.
### About Versioning
Minima has `dated-versioning`.
Development: `yy.mm.dd.patch` (eg. 26.05.16.1)
Release: `y.major.minor` (eg. 26.1.0 = 1.0)
### About lifecycle
1. Development Patch (each merge - patch)
2. Development Build (minor)
3. Development Release (major)

## Changlog
#### 26.5.16.1 - 26.0.0
- added read file
- added error printing
- added printing file
- changed printing file to mma_debug
- changed error printing to mma_error

#### 26.5.16.2 - 26.0.0
- created tokenizer file


## Getting Started
1. Using the minima cli to read your code
`mma main.mma --readfile`

## Tasks
- [x] argument parser
- [x] read_file
- [ ] write_file