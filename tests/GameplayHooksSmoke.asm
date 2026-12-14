OPTION CASEMAP:NONE
EXTERN QpGameplayHook:PROC
EXTERN QpLtkObserveHook:PROC
EXTERN g_qpLtkObserveTrueTarget:QWORD
EXTERN g_qpLtkObserveFalseTarget:QWORD
EXTERN g_tickSmokeCount:DWORD
EXTERN g_ltkAndSmoke:QWORD
EXTERN g_ltkRaxSmoke:QWORD
PUBLIC InvokeGameplayHookSmoke
PUBLIC InvokeGameplayDoubleSmoke
PUBLIC InvokeLtkHookSmoke
PUBLIC QpGameplayTick
.code
InvokeGameplayHookSmoke PROC FRAME
    push rbx
    .pushreg rbx
    push rsi
    .pushreg rsi
    push rdi
    .pushreg rdi
    push r12
    .pushreg r12
    push r13
    .pushreg r13
    push r14
    .pushreg r14
    push r15
    .pushreg r15
    sub rsp,0D0h
    .allocstack 0D0h
    .endprolog
    mov rax,rcx
    jmp QpGameplayHook
InvokeGameplayHookSmoke ENDP
InvokeGameplayDoubleSmoke PROC
    jmp InvokeGameplayHookSmoke
InvokeGameplayDoubleSmoke ENDP
QpGameplayTick PROC
    inc dword ptr [g_tickSmokeCount]
    mov rax,0DEADBEEFh
    pxor xmm0,xmm0
    ret
QpGameplayTick ENDP
InvokeLtkHookSmoke PROC FRAME
    push rdi
    .pushreg rdi
    sub rsp,20h
    .allocstack 20h
    .endprolog
    mov rax,r9
    mov r9d,ecx
    lea rcx,ltk_true
    mov qword ptr [g_qpLtkObserveTrueTarget],rcx
    lea rcx,ltk_false
    mov qword ptr [g_qpLtkObserveFalseTarget],rcx
    jmp QpLtkObserveHook
ltk_true:
    mov qword ptr [g_ltkRaxSmoke],rax
    mov qword ptr [g_ltkAndSmoke],rdi
    mov eax,1
    jmp ltk_return
ltk_false:
    mov qword ptr [g_ltkRaxSmoke],rax
    mov qword ptr [g_ltkAndSmoke],rdi
    xor eax,eax
ltk_return:
    add rsp,20h
    pop rdi
    ret
InvokeLtkHookSmoke ENDP
END
