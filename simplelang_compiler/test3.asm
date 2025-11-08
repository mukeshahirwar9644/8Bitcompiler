.text

ldi A 10
mov M A 0
ldi A 10
mov M A 1
mov A M 0
mov B A
mov A M 1
cmp
je %label0
jmp %label1
label0:
mov A M 0
mov B A
ldi A 5
add
mov M A 0
label1:

hlt

.data

