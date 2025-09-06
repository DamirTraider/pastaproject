.code
extrn ocode: QWORD
extrn asa: QWORD
extrn fl1ag123: QWORD
mechanic1hk proc
    cmp fl1ag123,0
        je near ptr osn
    cmp fl1ag123,1
        je near ptr neosn
    jmp ocode
mechanic1hk endp
osn proc
    lea rax,[rcx+220]
    jmp ocode
osn endp
neosn proc
    lea rax,[asa]
    jmp ocode
neosn endp
end