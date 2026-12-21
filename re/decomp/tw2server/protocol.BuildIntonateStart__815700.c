
/* WARNING: Removing unreachable block (ram,0x00815771) */

void func_815700(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined8 param_4,
                undefined1 param_5,undefined8 param_6,undefined8 param_7)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_23;
  undefined1 uStack_1f;
  undefined1 uStack_1e;
  undefined1 uStack_1d;
  undefined4 uStack_1c;
  
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_1f = (undefined1)param_4;
  uStack_1e = (undefined1)((uint)param_4 >> 8);
  uStack_23 = param_3;
  uStack_1d = param_5;
  uStack_1c = param_1;
  func_803a60(0xffffff80,param_2,&uStack_23,0xb,0xb,param_6,param_7);
  return;
}

