# Signals and the АРМ

## Signals now: as in RTS

On RTS routes the signals work by the route's own scripts (`sigcfg.dat`,
`sigscr.dat`). UndoRTS runs these scripts as RTS does: the same lights,
the same rules. The cab signalling (АЛСН, КЛУБ, САУТ) takes its aspect
from these signals.

In single player switches and routes are set on the track map
(Ctrl+Alt+F7). In a network game the dispatcher does it.

## The dispatcher's console on the server

The UndoRTS server is in charge of a network game. The dispatcher works
at its console: he sees the route from above, puts trains on the track,
sets routes, throws switches, clears signals and talks to the drivers on
the radio. A route is set in one action: the server first checks the
whole way, then throws the switches, holds them until the train has
passed and clears the signals. Details: [for
dispatchers](../players/dispatchers.md).

## The АРМ ДСП / ДНЦ and the trainer

**АРМ** means a workstation. On a real railway two people work at one:
the station's duty officer (**ДСП**) and the train dispatcher (**ДНЦ**).

- The **ДСП** is in charge of one station: he sets routes on its diagram,
  receives and sends off trains.
- The **ДНЦ** runs a whole section of several stations and draws the
  train graph (**ГИД**).

UndoRTS makes its own АРМ, like the real one: the station's diagram, a
log, a queue of routes, responsible commands with a confirmation, the
selector phone. It is a separate program, `undorts-arm.exe`. It has a
**trainer**: a training line where trains run by themselves, on the
signals. There one can learn the ДСП's or the ДНЦ's work, cause faults
and save a recording of the shift. Over the network several people work
on one line, each at his own station.

## UndoRTS's own signalling: the plan

The next big step is UndoRTS's own signalling and interlocking for RTS
routes. Its idea:

- the track, the signals and the rules that light them are kept apart;
- the server makes every decision, the players see what it sends;
- a route is set in one operation after every check; a signal clears
  only for a set route, not because the switches happen to lie right;
- the ДСП, the ДНЦ and automation all use the same commands;
- stations, block sections and routes are worked out from the track and
  the signals by themselves; the author only corrects where that went
  wrong;
- the CIS rules come first (ПТЭ, ИСИ).

Then the АРМ will work on real routes with players' trains. For now that
is a plan: on RTS routes the signals work by RTS's scripts.

## More

- [Signals](../signals.md): how UndoRTS runs RTS's signal scripts.
- [RTS's and UndoRTS's signals](../signals-rts-vs-undorts.md): how they
  differ.
- [Native signalling: the plan](../native-signalling.md) and
  [its implementation plan](../native-signalling-implementation.md).
- [The trainer's recordings](../signalling-recordings.md).
- [UndoRTS's server](../server.md): the dispatcher's console.
