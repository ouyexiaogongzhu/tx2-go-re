
void func_950120(int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int iVar1;
  int unaff_R14;
  undefined1 auVar2 [16];
  undefined1 uStack0000000000000000;
  int iStack0000000000000008;
  undefined8 uStack0000000000000010;
  undefined8 uStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined *puStack_20;
  int iStack_18;
  undefined **ppuStack_10;
  
  iStack0000000000000008 = param_1;
  uStack0000000000000018 = param_3;
  uStack0000000000000010 = param_2;
  uStack0000000000000020 = param_4;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  ppuStack_10 = (undefined **)0x0;
  auVar2 = func_0x00af5640(param_5);
  func_0x00ae0d00(iStack0000000000000008,auVar2._0_8_,auVar2._8_8_);
  iVar1 = iStack0000000000000008 + 0x28;
  func_0x00a47ea0();
  puStack_20 = &tx2_internal_server___Server__onBaseAppPacket_func1;
  ppuStack_10 = &puStack_20;
  iStack_18 = iVar1;
  func_0x009502c0(iStack0000000000000008,uStack0000000000000010,uStack0000000000000018,
                  uStack0000000000000020,param_5);
  (*(code *)*ppuStack_10)();
  return;
}

