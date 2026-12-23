# Names that differ between the two games. Read by the other scripts; CNC3_TITLE is "tiberium" (default) or "kane".
case "${CNC3_TITLE:-tiberium}" in
  tiberium) NAME="Tiberium Wars"; LABEL=$NAME; PROGRAM=RetailExe/1.9/cnc3game.dat; PATCH="patch 1.9"; PACKAGE=io.github.sausagerolls.cnc3; ICON=tiberium; ICON_FRONT=android-foreground-tiberium; ICON_COLOUR="#123A1C" ;;
  kane) NAME="Kane's Wrath"; LABEL="Kane\\\\'s Wrath"; PROGRAM=RetailExe/1.2/cnc3ep1.dat; PATCH="patch 1.2"; PACKAGE=io.github.sausagerolls.cnc3.kane; ICON=kane; ICON_FRONT=android-foreground-kane; ICON_COLOUR="#4A1010" ;;
  *) echo "ERROR: CNC3_TITLE must be tiberium or kane" >&2; exit 2 ;;
esac
