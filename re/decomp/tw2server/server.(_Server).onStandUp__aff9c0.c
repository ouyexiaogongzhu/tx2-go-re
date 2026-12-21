
void func_aff9c0(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int unaff_R14;
  undefined1 auVar1 [16];
  undefined1 uStack0000000000000000;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined *puStack_18;
  undefined *puStack_10;
  
  uStack0000000000000018 = param_3;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  puStack_18 = &UNK_00c42360;
  puStack_10 = &UNK_0100fd70;
  auVar1 = func_0x004cc9c0(&UNK_00cf58b2,0x1c,&puStack_18,1,1);
  func_0x00affac0(param_1,param_2,0,uStack0000000000000018,uStack0000000000000020,
                  uStack0000000000000028,auVar1._0_8_,auVar1._8_8_);
  return;
}

