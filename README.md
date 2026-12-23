# mvsh, the Modern Verbose SHell

**mvsh is a shell designed for use with the Linux kernel, written to ease debugging and troubleshooting for developers and technical users. It is the core of a flexible modern environment that allows for finer control over program output, increasing access to runtime information when you need it and keeping things tidy when you don't.**

Well, that's the goal anyway. But what is mvsh *right now*? What's actually been implemented? What do I have to look forward to?

mvsh is a simple, mostly functional Linux command-line shell that allows for the execution of any of your system's external commands, as any shell should. It successfully handles the parsing and forwarding of most basic commands with whitespace-delimited arguments. It has support for the `exit` and `cd` built-in commands (which is probably bare minimum if you actually want to use the thing.) It also boasts a set of `history` commands which allow you to view, rerun, or destroy your command history -- and by "boasts," I mean I'm really proud that I got this working as well as it does.

For now, I probably wouldn't recommend trying to use mvsh, as it doesn't yet have any advantages over any other shell; it's just worse. But please check back on me in the future if you're interested! The goal is to ultimately add support for two new `stdio` streams, `stdwrn` and `stddbg`, and introduce a simple mechanism for toggling and redirecting the (now four!) output streams, and then start rebuilding or modifying common existing tools and commands to make full use of the new streams!

For the moment, I'm mostly hoping to keep working on this as a solo project, but if you're interested in contributing, I'd love to hear from you!

**AI Disclaimer**: No part of this repository's code or the accompanying text was created by generative AI, nor will any code or text be created by generative AI for this project at any point in the future. I have very infrequently (once, as of 2026-12-23) consulted generative AI pertaining this project for the purpose of better understanding hard-to-diagnose bugs, without providing code as part of the prompts or deriving code from its response. I do not consent to the use of my code or accompanying text in the training or testing of any generative AI model of any scale. I do not consent to the use of my code or accompanying text in prompting any generative AI model of any scale, regardless of whether the aforementioned model collects data from such prompts.
