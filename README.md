
# Another Serious Sam 2 Redo DLL Template

  

This repo serves as both the code that I use for my own Serious Sam 2 mod along with being a template for other modders to work off of to make their own custom dlls for Serious Sam 2.

  

### Disclosure:

This repo is a heavily modified and streamlined version of [typhoonbuster's Coop Lobby Mod](https://github.com/typhoonbuster/Serious_Sam_2_Coop_Lobby). AI was heavily used in writing that version. As a result, I have rewritten a good amount of the code and decided to make this repo public for everyone to use and modify with the purpose of having a more readable and usable resource for Serious Sam 2 modding. All alterations I have personally made for this repo were done on my own without AI-generated code. Not everything so far has been rewritten however, so do be aware of that.

  

## How it works

  

Whenever you run a mod for Serious Sam 2, you may see a file in the ``Content`` folder with a ``.mod`` file extension. If you open that folder in a text editor, it will show a list of all modules (which is what the engine refers to dlls under the hood) that opening this game mod will load.

  

An unmodified ``.mod`` may look like the following:

```

MODULES =

Sam2Game

<TOOLS>Sam2GameGui

;

```

  

Meanwhile for my mod, its file, ``AnotherSS2Redo``, looks like this:

```

MODULES =

Sam2Game

ASS2R

<TOOLS>Sam2GameGui

;

```

  

In this case, my mod will not only load ``Sam2Game.dll`` and ``Sam2GameGui.dll``, it will also load ``ASS2R.dll``.

  

The custom dll works to overwrite functions in ``Sam2Game.dll`` by creating hooks so that a call to a specific function will redirect to a custom function that I have defined in my file.

  

## Building

Note: This version of the repo requires more steps to get a working build environment. The original version of this project was completely self-contained and used no external libraries. If you wish to use that version, it has been preserved in the ``Legacy-GNU`` brach.

You must have a GNU system with ``make, LLVM, and LLD`` installed in order to build this project. If you are using Windows, it is highly recommended that you use [Git Bash](https://git-scm.com/book/en/v2/Appendix-A:-Git-in-Other-Environments-Git-in-Bash) or [WSL](https://learn.microsoft.com/en-us/windows/wsl/install) as your build environment. If you are using Windows, make sure that the paths to ``Visual Studio and Windows Kits`` matches what is in the makefile. If you are using Linux or WSL, you will need to have [xwin](https://github.com/Jake-Shadle/xwin) and [llvm-21](https://apt.llvm.org/llvm.sh) or above installed.

If you have xwin installed and are not using Windows, use it to get the x86 Windows SDK with the command:
```
xwin --accept-license --arch x86 splat --output ~/xwin
``` 

  

Once your environment is set up, simply run the makefile like you normally would by typing the following into your terminal:

  

```
make
```

A folder called ``out`` will be created. Inside of it, the ``Bin`` folder will hold your compiled dll. Bring that dll over to your Serious Sam 2 installation and place it into its ``Bin`` folder (This is the same folder as your ``Sam2.exe`` executable btw).

  

## How to make your own module

  

If you plan to make your own module, it is highly recommended that you are familiar with how to use [Ghidra](https://github.com/nationalsecurityagency/ghidra) or some other similar decompiler. You'll need it to see how the original functions work and what their signatures are. Thankfully, Serious Sam 2 exports most of its symbols, so searching for a specific function is not too difficult!

  

Serious Sam 2 modules need 3 things: Two functions called ``<NAME OF YOUR DLL FILE>_Startup_t`` and ``<NAME OF YOUR DLL FILE>_Cleanup`` along with a 'Beacon' object. If at least one of these three requirements are not met, the game will refuse to load the module. It is **crucial** that your filename and the name which appears in the function signatures are exactly the same.

  

``<NAME OF YOUR DLL FILE>_Startup_t`` runs whenever your module is first loaded, which is usually during the game's startup. This is where the module sets up the Beacon object and works to overwrite some of ``Sam2Game.dll``'s functions for the hooks. This is why our dll must be loaded **after**  ``Sam2Game.dll`` as seen with the order in the example ``.mod`` file above. Meanwhile ``<NAME OF YOUR DLL FILE>_Cleanup`` is run when the game closes and modules are deloaded. If you do anything with dynamically allocated memory, this is likely where you should deallocate to avoid any memory leaks.

  

I'll be the first to admit that my knowledge regarding what exactly Beacons are and what they do is extremely limited. That being said, I openly invite discussion regarding topics that are still relatively unknown.

  

If you are changing the name of your module, change both the names of the functions shown above along with the export path in the makefile.

  

Also, this module will output debug data to a file with the default name of ``ASS2R_Debug.log``. You can change the name of this file in the main startup function.

  

## License

  

  

GNU General Public License, version 2: see [LICENSE](LICENSE).

  

  

This project is not affiliated with Croteam or Devolver Digital. Serious Sam is a trademark of its

  

owners.
