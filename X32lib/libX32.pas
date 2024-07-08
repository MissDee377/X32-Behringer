
unit libX32;
interface

{
  Automatically converted by H2Pas 1.0.0 from C:\Users\D.Anne\Documents\GitHub\X32-Behringer\libX32.paslibX32.tmp.h
  The following command line parameters were used:
    -e
    -p
    -D
    -w
    -o
    C:\Users\D.Anne\Documents\GitHub\X32-Behringer\libX32.pas
    C:\Users\D.Anne\Documents\GitHub\X32-Behringer\libX32.tmp.h
}

type
  PPchar=^Pchar;
  const
    External_library='libX32Lib.dll'; {Setup as you need}

  { Pointers to basic pascal types, inserted by h2pas conversion program.}
  






  Type

  PFILE  = ^FILE;
{$IFDEF FPC}
{$PACKRECORDS C}
{$ENDIF}


  { PROBLEMS }
  { FILE * }
  { char **list }
  { VARARGS used }






  function validateIP4Dotted(s:Pchar):longint;cdecl;external External_library name 'validateIP4Dotted';

  function X32Connect(Xconnected:longint; Xip_str:Pchar; Xport_Str:Pchar; btime:longint):longint;cdecl;external External_library name 'X32Connect';

  function X32Send(buffer:Pchar; lentgh:longint):longint;cdecl;external External_library name 'X32Send';

  function X32Recv(buffer:Pchar; time_out:longint):longint;cdecl;external External_library name 'X32Recv';

{ # MUST call X32logfile, before using X32logf()  }
  procedure X32logfile(var f:FILE);cdecl;external External_library name 'X32logfile';
  { FILE* }
  procedure X32logf(header:Pchar; buf:Pchar; len:longint);cdecl;external External_library name 'X32logf';

  function X32RpnCalc(s:PPchar; t:Pchar):double;cdecl;external External_library name 'X32RpnCalc';

(* Const before type ignored *)
  procedure die(msg:Pchar);cdecl;external External_library name 'die';

  procedure push(v:double);cdecl;external External_library name 'push';

  function pop:double;cdecl;external External_library name 'pop';

  function Xcparse(buf:Pchar; input:Pchar):longint;cdecl;external External_library name 'Xcparse';

  procedure Xdump(buf:Pchar; len:longint; debug:longint);cdecl;external External_library name 'Xdump';

{ # MUST call X32Infile before using any of the printf functions  }
  procedure X32Infile(var f:FILE);cdecl;external External_library name 'X32Infile';
  function XOff_On(buf:Pchar; k:longint; Crit_0:Pchar):longint;cdecl;external External_library name 'XOff_On';
  function Xr_float:single;cdecl;external External_library name 'Xr_float';
  function Xp_percent(buf:Pchar; k:longint):longint;cdecl;external External_library name 'Xp_percent';
  function Xp_linf(buf:Pchar; k:longint; xmin:single; lmaxmin:single; xstep:single):longint;cdecl;external External_library name 'Xp_linf';
  function Xp_logf(buf:Pchar; k:longint; xmin:single; lmaxmin:single; nsteps:longint):longint;cdecl;external External_library name 'Xp_logf';
  function Xp_int(buf:Pchar; k:longint):longint;cdecl;external External_library name 'Xp_int';
  function Xp_str(buf:Pchar; k:longint):longint;cdecl;external External_library name 'Xp_str';
  function Xp_list(buf:Pchar; k:longint; list:PPchar; list_max:longint):longint;cdecl;external External_library name 'Xp_list';
  { LIST }
  function Xp_fxlist(buf:Pchar; k:longint; list:PPchar; list_max:longint; var p_ival:longint):longint;cdecl;external External_library name 'Xp_fxlist';
  { LIST }
  function Xp_bit(buf:Pchar; k:longint):longint;cdecl;external External_library name 'Xp_bit';
  function Xp_frequency(buf:Pchar; k:longint; nsteps:longint):longint;cdecl;external External_library name 'Xp_frequency';
  function Xp_level(buf:Pchar; k:longint; nsteps:longint):longint;cdecl;external External_library name 'Xp_level';

  function Xsprint(bd:Pchar; index:longint; format:char; bs:pointer):longint;cdecl;external External_library name 'Xsprint';
  { VARARGS }
  function Xfprint(bd:Pchar; index:longint; text:Pchar; format:char; bs:pointer):longint;cdecl;external External_library name 'Xfprint';

  { VARARGS }

implementation


end.
 