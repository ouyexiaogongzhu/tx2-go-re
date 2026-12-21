
void func_b14d80(undefined8 *param_1,int param_2,undefined8 *param_3,undefined4 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  int extraout_RCX;
  int unaff_R14;
  undefined1 auVar1 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 *puStack0000000000000018;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  while (&puStack_18 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  func_0x0046562b();
  uStack_60 = func_0x0040ab80(*(undefined8 *)(extraout_RCX + 0x40),
                              *(undefined8 *)(extraout_RCX + 0x48));
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab00(*puStack0000000000000018);
  puStack_58 = &UNK_00c42360;
  uStack_40 = func_0x0040ab00(uStack0000000000000030);
  puStack_48 = &UNK_00c42360;
  uStack_30 = func_0x0040ac20(uStack0000000000000028,uStack0000000000000030,uStack0000000000000038);
  puStack_38 = &UNK_00c40180;
  uStack_20 = func_0x0040aa80(param_4);
  puStack_28 = &UNK_00c423e0;
  uStack_10 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_18 = &UNK_00c42c20;
  auVar1 = func_0x004cc9c0(&UNK_00d4791c,0x7a,&puStack_68,6,6);
  func_0x00530e00(*puStack0000000000000008,auVar1._0_8_,auVar1._8_8_);
  return;
}

