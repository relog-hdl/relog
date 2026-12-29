# relog (WIP)

**ACHTUNG!** This project is **work in-progress**. Use at your own risk.

This is a work-in-progress transpiler for Relog, an experimental HDL based on
Verilog, which attempts to condense its syntax, make the code more readable and
understandable at a glance, while staying true to the core ideas that make
Verilog good in the first place.

If you want an idea of what Relog looks like in terms of syntax, imagine
smashing C/C++ and Verilog together. What you get is Relog.

It should be noted, however, that Relog is *not* one of those "write hardware
description in a programming language of your choice" projects. It is an HDL,
not a translation layer which attempts to use programming languages to describe
hardware, a task which they are unequivocally ill-suited for.

If you are still reading this, and are still interested, you should know that
there is (an everchanging) section with examples at the end of this document.

## Project Structure

The main executable of the project is called `rlc`. It takes one or more
Relog source files as its arguments, and outputs a single Verilog source file,
with the default name of `a.out.v`, which can be changed to one of your
choosing via the `-o` option (more on that in the 'Practical Considerations'
section below).

Structures which are related to the Relog abstract syntax tree are separated
into a statically linked library, contained within a git submodule and called
`librelog`.

### `librelog`

As of today, `librelog` only consists of abstract syntax tree structures and
related functions and methods.

Eventually, however, `librelog` will be expanded and will contain structures,
functions and methods that are related to working with _Relog object files_,
which will contain highly-integrable fragments of a Relog AST, as well as
symbol tables, to speed up compilation time on large projects while making
Relog workflows more flexible than they otherwise would be.

The intent is to provide an interface for working with Relog object files to
other tools, which will then be able to link object files without having to
implement a Relog-parsing frontend or a Verilog-producing backend. This would
allow you to create, for instance, a tool that links Relog object files based
on instructions written in a simpler language with a syntax similar to that of
OpenFirmware device trees.

### `rlc`

Fair warning: project structure is subject to change.

```
:                                                                             :
:            |----------\--------\------------\-------------\--------------|  :
:    Phases  |  Inliner  \  Lex   \   Parse    \   Reform    \    Tidy     |  :
:            | +Decanter /        /            /             /             |  :
:            |----------/--------/------------/-------------/--------------|  :
:            ^          ^        ^            ^             ^              ^  :
:            |          |        |            |             |              |  :
:        Relog      Cleaned up   Tokens      AST   Verilog-convertible     |  :
:  source code        source                               AST             /  :
:                                                                         /   :
:                                                      Verilog     ______/    :
:                     |----------------------|         source code            :
:      Facilities     | Diagnostic Messaging |                                :
:                     |----------------------|                                :
 '                                                                           '
      '                                                                '  
            '                                                    '  
                  '                                        '  
                        '                            '  
     |---------------------\-----------------------|  
     |      Bootstrap       \       Pipeline       |     Initialization flow
     |  (sets up services)  /  (utilizes services) |  
     |---------------------/-----------------------|  

-------------------------------------------------------------------------------

               |---------|  |--------|  |------------|  
    Services   | Logging |  | Config |  |   Source   |  
               |         |  |        |  |   Stack    |  
               |---------|  |--------|  |------------|  

               |--------|  |----------|  
         Lib   | Domain |  |  Source  |  
               |--------|  | File I/O |  
                           |----------|

		Util        (only things which should really have been std::x)  

```

The project is built as two applications, the bootstrap application and
the pipeline application. The bootstrap sets up the services which the pipeline
application uses.

The application layer is built on top of the service layer, and the
service layer is built on top of the library layer, which uses components from
the util layer.

The philosophy of the layered architecture is pretty standard: any component
of a layer may use anything from any layers beneath it, but not from any other
components of the same layer or from any layer above it.

The pipeline application is conceptually split into the facilties layer
and the phases layer, with phases being the meat of the whole project.

There is currently only one facility planned for implementation, the diagnostic
messaging facility, which will provide diagnostic message logging capabilities
to all phases and will be built on top of the logging layer, with additional
structures and helper functions for diagnostic messages, specifically.

The purposes of the phases are as follows:

* **Inliner Phase:** removes comments from the character stream, then interprets
  preprocessor directives and manages the character stream accordingly
* **Lex Phase:** interprets the character stream, producing tokens, which are
  linked to character sequences and have a specific lexical meaning
* **Parse Phase:** interprets the token stream, building an abstract syntax tree
* **Reform Phase:** modifies the abstract syntax tree using pre-defined patterns
  and procedures to reduce the tree to only Verilog-compatible constructs
* **Tidy Phase:** performs final clean up, decides on the formatting for the
  output code and writes Verilog code to output stream

Each phase may or may not be split into microphases, the amount and functions
of which are undetermined at this point.

#### Subsystem Status

| Lib             | Location         | Status               |
|-----------------|------------------|----------------------|
| Domain          | `src/lib/domain` | usable               |
| Source File I/O | `src/lib/io`     | preliminary          |

| Service               | Location               | Status                  |
|-----------------------|------------------------|-------------------------|
| Logging               | `src/service/logging`  | usable                  |
| Config                | `src/service/config`   | usable                  |
| Source Stack          | `src/service/source`   | preliminary             |

| Application | Location        | Status\*    |
|-------------|-----------------|-------------|
| Bootstrap   | `src/bootstrap` | usable      |
| Pipeline    | `src/pipeline`  | usable      |

\*status of applications indicates the state of the control flow code, and not
of individual components which comprise the application and are invoked in the
control flow

| Facility             | Location                        | Status      |
|----------------------|---------------------------------|-------------|
| Diagnostic Messaging | `src/pipeline/facility/diagmsg` | preliminary |

| Phase   | Location\*                   | Status                      |
|---------|------------------------------|-----------------------------|
| Inliner | `src/pipeline/phase/inliner` | usable with caveats\*\*     |
| Lex     | `src/pipeline/phase/lex`     | preliminary                 |
| Parse   | `src/pipeline/phase/parse`   | preliminary                 |
| Reform  | `src/pipeline/phase/reform`  | preliminary (very early)    |
| Tidy    | `src/pipeline/phase/tidy`    | preliminary                 |

\*note that the names of the phases have been chosen carefully to make their
order, when sorted alphabetically by name, the same as their execution order

\*\*usable for an include guard and basic macros, does not currently support
expression-based `#if` directives, stringification and concatenation, can be
buggy with what it recognizes as empty arguments

## Practical Considerations

### Cloning

This project uses git submodules, make sure to clone them:

```
git clone --recurse-submodules git@github.com:relog-hdl/relog.git
```

Or for an already-cloned repository:

```
git submodule update --init --recursive
```

### Building

This project uses CMake, so building it is trivial:

```
cmake .
make -j4	# or replace with reasonable amount of threads
```

GNU Flex and Bison are required and can usually be obtained through your
package manager as `flex` and `bison` packages, respectively.

Git, if installed, is used to extract current branch and commit hash for the
version header. The version header is updated on each CMake re-configuration.

### Running

The main executable is generated inside the `rlc` directory. Provide it with
as many source files as you wish to and watch it do stuff.

Available options and their behavior are intentionally made very similar to
the ones provided by GCC:

The `-E` (or `--preprocess`) option will stop `rlc` after preprocessing stage
and will direct its output to `stdout` by default.

Using the `-o` (or `--output`) option, you can direct the output to a file of
your choice, or to `stdout` instead with `-o -`.

By passing the `-f` (or `--flag`) option a value of `dump-tree-raw` (like this:
`-fdump-tree-raw`), you can make `rlc` print its internal abstract syntax tree
structure to the output stream without generating Verilog code from it. In a
similar vein, you can use `-fdump-scopes-raw` to make `rlc` dump its internal
scope & symbol table structures.

Default filenames are `a.out.v` for Verilog code, `a.out.t` for abstract
syntax tree dumps and `a.out.sym` for scope & symbol table dumps.

Defines can be added and removed with `-D` (or `--define-macro`) and `-U` (or
`--undefine-macro`) options, respectively, the same way you would do with GCC.

Include directories can be added with the `-I` (or `--include-directory`)
option. There are also `--iquote`, `--isystem`, `--idirafter` and
`--include-directory-after` options, which, again, behave as you would expect
them to behave with GCC, except they are GNU `getopt_long` options, so double
dashes and a separator between the name of the option and the include
directory path are required.

#### Adjusting Dynamic Logging

By default, `rlc` is compiled with a default log level of `info` and with
dynamic logging enabled. Dynamic logging allows you to reconfigure logging
levels without re-compiling the `rlc` binary via the `--log` option, like this:

```
rlc --log debug,pipeline/inliner=flow -o - main.rl
```

The above command will set the general log level to `debug`, and the log level
for the `pipeline/inliner` logging domain to `flow`, allowing you to better
inspect the things happening inside inliner as compilation progresses. This
command will also not write the resulting Verilog code to a file, but instead
dump it onto the output stream because of the `-o -` option, which is quite
useful for quick debugging.

The `--log` option can be invoked however many times you like. Each option will
get processed sequentially as if it was smushed into one big `--log` option. Do
note, however, that the log levels are set hierarchically and in order, meaning
that `--log pipeline=flow` sets the log level to `flow` for the whole `pipeline`
domain, which includes `pipeline/inliner`, `pipeline/lex`, etc. subdomains.
Setting the log level for a domain therefore effectively overrides all previous
`--log` option invocations for its subdomains.

What this means in practice, is that you should generally put `--log` option
entries in the order of narrowing domain scope.

### Contributing

You should probably run pre-commit hooks installation first:

```
pre-commit install
```

Note that this should also be done for submodule repositories.

These are there not so much as an official 'holy grail' style guide that
_every_ commit _must_ adhere to, as they are a starting point for what style
this project considers reasonable. Sometimes ignoring them is necessary to
produce code that is actually good. Use your own judgement.

Same goes for compiler warnings that are treated as errors. Use `#pragma`
statements to ignore when necessary to write good code. (No, Mr. Compiler,
I don't care that a `bison`-generated variable that I can affect in no way
whatsoever shadowed my logger, now shut up)

## Examples

Complete examples which you can compile may be found in the
[relog-examples](https://github.com/relog-hdl/relog-examples) repository.

If you are just wondering what Relog looks like, however, here are some quick
snippets:

### Comments

```
// single-line

/*
 * multi-line
 */

// code-disabling:
/---
module test(in foo, out bar) {
/---
	bar <- foo;
---/
}
---/ // they can nest without an error!
```

### Preprocessor directives

```
`include "file.rl"
// lookup relative to current directory, then in
// in include directories passed to `rlc` with options
// (just as in C/C++)

`include <file.rl>
// lookup in regular & system include directories
// (just as in C/C++)

`define VALUE_MACRO 42
`define FUNCTION_MACRO(TEST) ((TEST) + VALUE_MACRO)
```

`` ` `` is used instead of the usual `#` of the C preprocessor because `#` is
reserved for the delay control operator, which you can use wherever you would
expect to be able to use it.

### Modules

Module declarations:

```
module foobar();
```

Module definitions (different thing!):

```
module foobar(in a, out b) {
	b <- a; // this is a continous assignment
	        // same as Verilog's assign b = a;
}
```

Parameters are also supported:

```
module bitwise_and #(WIDTH = 8) (
	in [WIDTH-1:0] arg1,
	in [WIDTH-1:0] arg2,
	out [WIDTH-1:0] output
) {
	output <- arg1 & arg2;
}

module top() {
	reg [15:0] a = 3, b = 7, c;

	bitwise_and #(16) ander(a, b, c);
}
```

Module instantiation syntax:

```
bitwise_and test(wire1, wire2, wire3);
// Verilog-style with positional connections, valid

bitwise_and test{wire1, wire2, wire3};
// Cpp-style with positional connections, also valid

bitwise_and #(WIDTH: 16) test{arg1: wire1, arg2: wire2, output: wire3};
// named parameter & connection syntax
```

### Nets & Assignments

Net/reg declarations:

```
wire i_am_a_wire;
wire [15:0] i_am_a_16_bit_bus;

reg i_am_a_register;
reg [31:0] i_am_a_32_bit_register;

trireg and_i_like_trains; // shwoooooom
                          // (that is, the parser dies x_x)
```

Assignments:

```
foo <- bar; // continous
foo = bar;  // blocking
foo <= bar; // non-blocking
```

### Standard Constructs

```
if(...)
	if(...)
		...;
	else
		...;
// same old dangling else behavior

// curly braces are also legal, as you would expect:
for(...) {
	...
}

// and even this is a thing:
do
	...;
while(...);

switch(signal) {
	case 2'b01,
	     2'b10:
		... // cases do not fall through, no break required
	default:
		...
}

zswitch(signal) { ... } // casez
xswitch(signal) { ... } // casex
```

### HDL-Specific Constructs

Initial & always blocks:

```
// this is an initial block:
@init {
	...
}

// this is an always block:
@p clk, @n rst_n {
	...
}

// this is an always block
// with automatic sensitivity list generation:
@* {
	...
}

// and this is a simple event control operator:
@p signal;
/*       ^
 *       |
 *  the difference is here
 */
```

Generate stataments:

```
generate(i) for(...) {
	...
}

generate(i) if(...)
	...;

generate(i) switch(...) {
	...
}
```

Repeat statements:

```
repeat(5) ...; // repeats a statement 5 times

repeat(42) {
	... // repeats these statements 42 times
}
```
