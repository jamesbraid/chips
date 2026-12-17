# Cobalt graphics: the Windows NT and Linux software

What the NT miniport, display driver, OpenGL driver and the Linux frame buffer driver do. The page moved to the cobalt repository: [devices/cobalt-graphics/nt-software.md](https://github.com/jamesbraid/cobalt/blob/main/devices/cobalt-graphics/nt-software.md).

In short: the NT 4.0 and Windows 2000 stack is a miniport (`sgcomp.sys`), a display driver (`sgcodd.dll`) and an OpenGL driver (`sgcoicd.dll`); Windows 2000 adds a frame buffer driver and boot video driver (`sglfb.sys`, `sgibvid.dll`). Linux drives only the display back end, through a frame buffer driver, and reserves the top 8 MB of memory as the frame buffer. What each does is software expectation; what the chips do in response is inferred.
