
void func_98e120(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4)

{
  char cVar1;
  undefined8 extraout_RCX;
  int unaff_R14;
  undefined1 auVar2 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined1 auStack_158 [20];
  undefined4 uStack_144;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  while (auStack_158 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_144 = param_4;
  uStack_140 = param_3;
  func_0x00465622();
  func_0x007dc580(extraout_RCX);
  func_0x00465970();
  cVar1 = func_0x00465970();
  if (cVar1 == '\0') {
    uStack_130 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_138 = &UNK_00c42c20;
    uStack_120 = func_0x0040ab00(uStack_140);
    puStack_128 = &UNK_00c42360;
    uStack_110 = func_0x0040aa80(uStack_144);
    puStack_118 = &UNK_00c42e20;
    auVar2 = func_0x004cc9c0(&UNK_00d354a0,0x5c,&puStack_138,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar2._0_8_,auVar2._8_8_);
    return;
  }
  func_0x00465970();
  func_0x0098e360(puStack0000000000000008,iStack0000000000000010);
  return;
}

