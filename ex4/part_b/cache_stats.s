/* 333135440 Peleg Sacher */
.section .text
.global average_access_time
.type average_access_time, @function
average_access_time:
    # enter
    pushq %rbp
    movq %rsp, %rbp

    # xmm0 = hit time
    # xmm1 = miss penalty

    # rdi = N
    addq %rsi, %rdi

    # checks if N is zero
    cmpq $0, %rdi
    je .n_zero

    # xmm3 = misses
    # xmm2 = N
    vcvtsi2sdq %rsi, %xmm3, %xmm3
    vcvtsi2sdq %rdi, %xmm2, %xmm2
    vcvtss2sd %xmm1, %xmm1, %xmm1

    # xmm2 = misses / N
    vdivsd %xmm2, %xmm3, %xmm2

    # xmm1 = (misses / N) * miss penalty
    vmulsd %xmm2, %xmm1, %xmm1

    # xmm0 = hit time + ((misses / N) * miss penalty)
    vaddsd %xmm1, %xmm0, %xmm0
    jmp .exit

.n_zero:
    vxorpd %xmm0, %xmm0, %xmm0

.exit:
    movq %rbp, %rsp
    popq %rbp
    ret

.global estimated_total_time
.type estimated_total_time, @function
estimated_total_time:
    # rdi = hits
    # rsi = misses
    # xmm0 = hit time
    # xmm1 = miss penalty

    # enter
    pushq %rbp
    movq %rsp, %rbp

    # rbx = N
    pushq %rbx
    movq %rdi, %rbx
    addq %rsi, %rbx

    # xmm0 = average access time
    call average_access_time

    # xmm1 = N
    vcvtsi2sdq %rbx, %xmm1, %xmm1
    # xmm0 = N * average access time (A)
    vmulsd %xmm1, %xmm0, %xmm0

    # rax = N * A (long)
    vcvttsd2si %xmm0, %rax

    # exits
    popq %rbx
    movq %rbp, %rsp
    popq %rbp
    ret
