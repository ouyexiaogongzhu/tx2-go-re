
undefined8 func_578840(undefined8 param_1,undefined8 param_2)

{
  dword *pdVar1;
  undefined8 uVar2;
  undefined8 *puVar3;
  dword dVar4;
  int extraout_RBX;
  int extraout_RBX_00;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000008;
  undefined8 uStack0000000000000010;
  
  uStack0000000000000008 = param_1;
  uStack0000000000000010 = param_2;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  pdVar1 = (dword *)func_0x0040d440(&UNK_00c46f20);
  func_0x00497b20(uStack0000000000000008,uStack0000000000000010,pdVar1,4,4,4);
  if (extraout_RBX != 0) {
    return 0;
  }
  dVar4 = *pdVar1;
  dVar4 = dVar4 >> 0x18 | (dVar4 & 0xff0000) >> 8 | (dVar4 & 0xff00) << 8 | dVar4 << 0x18;
  if (dVar4 == 0) {
    puVar3 = (undefined8 *)func_0x0040d440(&UNK_00c6b3c0);
    puVar3[1] = 0xf;
    *puVar3 = &UNK_00cdd056;
    return 0;
  }
  if (0x400000 < dVar4) {
    return 0;
  }
  uVar2 = func_0x0044af40(&UNK_00c42ea0,dVar4);
  func_0x00497b20(uStack0000000000000008,uStack0000000000000010,uVar2,dVar4,dVar4,dVar4);
  if (extraout_RBX_00 == 0) {
    return uVar2;
  }
  return 0;
}

