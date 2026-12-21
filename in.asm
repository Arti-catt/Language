in
popr ax
in
popr bx
in
popr cx
pushr bx
pushr bx
mul
push 4
pushr ax
mul
pushr cx
mul
sub
popr dx
pushr ax
push 0
je :SKIP0

pushr dx
push 0
jbe :SKIP1

pushr dx
sqrt
popr dx
push 2
out
push 0
pushr bx
sub
pushr dx
sub
push 2
pushr ax
mul
div
out
push 0
pushr bx
sub
pushr dx
add
push 2
pushr ax
mul
div
out
jmp :ENDIF1

:SKIP1
pushr dx
push 0
jae :SKIP2

push 0
out
jmp :ENDIF2

:SKIP2
push 1
out
push 0
pushr bx
push 2
pushr ax
mul
div
sub
out
:ENDIF2
:ENDIF1
jmp :ENDIF0

:SKIP0
pushr bx
push 0
je :SKIP3

push 1
out
push 0
pushr cx
sub
pushr bx
div
out
jmp :ENDIF3

:SKIP3
pushr cx
push 0
je :SKIP4

push 0
out
jmp :ENDIF4

:SKIP4
push 8
out
:ENDIF4
:ENDIF3
:ENDIF0
hlt
