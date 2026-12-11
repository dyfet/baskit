# About BASKIT

The Bayonne ASsembly KIT (BASKIT) is an experiment in designing a truly modern
assembler for classic CPU architectures, starting with the 6502 and 5800. It is
also an example of how C++20 can be used to produce such things. 

BASKIT will not support linkers but instead directly generates binary files and
rom-able images. Many of the classic architecture did not have linkers and object
libraries either. Linking and composition will be achieved at the source level
with include files and macro assembly instead.

Because BASKIT internally draws such a strong introspection of the code it
generates, it could possibly generate linkable object files as well, and maybe
will one day, especially if extended to architectures that more commonly had
these.

BASKIT is also meant to be used with modern tooling, especially in how it will
emit error messages, This will allow it to fit better with modern IDAs. It is
meant to be a table driven two pass assembler, for speed and accuracy. Unlike
classic assemblers, BASKIT does have a large metadata structure cache of each
line in memory, but given the vast size of modern ram, its actual ram use is
trivial, and one goal is speed.

Historically, the first commercial project I wrote was a 6502 editor /
assembler as a child that was sold thru Aardvark Technical Services for use
with Ohio Scientific computers. BASKIT is also a project I had started very
recently and while already blind.

## Configuration

This project uses cmake for configuration. It can be used directly with cmake
or with an IDE such as VSC, qtcreator, and CLion. This project supports
in-tree, out-off-tree, and in-source builds  For in-source builds, the mci
utility can be used to manage all builds and makes after bootstrap assuming you
have write access to the /usr/local prefix you are using. The ~/.local prefix
prefix may alternately be used

If you have kaigara installed you can also use `mci` to bootstrap and manage
this project in-source. Bootstrapping from a new checkout is then like this:

```
git clone baskit repo
mci -c
```

You can then use **mci** to manage all builds from the shell rather than cmake
and make / ninja. This is how I manage my project builds locally.

## Dependencies

BASKIT only requires a C++20 compiler, the C++ std library and cmake to build.
It has no other library dependencies. BASKIT can be built on any posix platform
such as Linux, BSD, etc, as well as on Microsoft Windows using MinGW / MSYS2.
or Linux hosted MinGW cross compilers. It may even build with MSVC, though I
do not know. BASKIT has modern error message reporting and can be used either
stand-alone on in the shell, in make files, or from IDEs such as Visual Code.

## Distributions

Distributions of this package will be provided as detached source tarballs made
from a tagged release from our internal source repository. These stand-alone
detached tarballs can be used to make packages for many GNU/Linux systems, and
for BSD ports. They may also be used to build and install the software directly
on a target platform.

## Licensing

BASKIT Copyright (C) 2025 David Sugar <tychosoft@gmail.com>,

This project is licensed using the GNU GPL 3.0 or later.

This program is free software: you can redistribute it and/or modify it under
the terms of the GNU General Public License as published by the Free Software
Foundation, either version 3 of the License, or (at your option) any later
version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A
PARTICULAR PURPOSE. See the GNU General Public License for more details.

