.set noreorder
.set noat

.section .data.ammo_maximums,"a",@progbits
.balign 2
.globl ammo_maximums
ammo_maximums:
    .2byte 200  # Ammo Clip
    .2byte 100  # Armor Piercing
    .2byte 100  # Flechette Clip
    .2byte 800  # Energy Unit
    .2byte 50   # Micro Missiles
    .2byte 10   # Dragonfire Missile
    .2byte 15   # Mine
