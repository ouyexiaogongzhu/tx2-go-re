
void func_80f4c0(uint param_1,uint param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  byte abStack_10 [8];
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
    param_1 = param_1 & 0xffffffff;
  }
  abStack_10[0] = 0;
  abStack_10[1] = 0;
  abStack_10[2] = 0;
  abStack_10[3] = 0;
  abStack_10[4] = 0;
  abStack_10[5] = 0;
  abStack_10[6] = 0;
  abStack_10[7] = 0;
  for (iVar1 = 0; iVar1 < 8; iVar1 = iVar1 + 1) {
    abStack_10[iVar1] =
         (byte)(param_2 >> ((byte)(iVar1 << 3) & 0x3f)) & -((uint)(iVar1 << 3) < 0x40);
  }
  func_801480(param_1,0x1c,abStack_10,8,8,param_3,param_4);
  return;
}

