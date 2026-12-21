
void func_9bee00(undefined8 *param_1,int param_2,undefined8 param_3)

{
  char cVar1;
  int iVar2;
  undefined8 extraout_RCX;
  char extraout_BL;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack_240;
  undefined1 auStack_1c0 [32];
  undefined8 uStack_1a0;
  undefined *puStack_198;
  undefined8 uStack_190;
  undefined *puStack_188;
  undefined8 uStack_180;
  undefined *puStack_178;
  undefined8 uStack_170;
  undefined *puStack_168;
  undefined8 uStack_160;
  undefined *puStack_158;
  undefined8 uStack_150;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_a0;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  while (auStack_1c0 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  uStack_1a0 = param_3;
  func_0x00465619();
  func_0x007ddc00(extraout_RCX);
  uStack_a0 = uStack_240;
  func_0x00465962();
  uStack_138 = uStack_a0;
  func_0x00465962();
  if (extraout_BL == '\0') {
    uStack_180 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_188 = &UNK_00c42c20;
    uStack_170 = func_0x0040ab00(uStack_1a0);
    puStack_178 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d22264,0x47,&puStack_188,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  iVar2 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if (DAT_01980f91 == '\0') {
    uStack_190 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_198 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d48c4d,0x7c,&puStack_198,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  else if (iVar2 == 0) {
    uStack_160 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_168 = &UNK_00c42c20;
    uStack_150 = func_0x0040ab80(uStack_130,uStack_128);
    puStack_158 = &UNK_00c42c20;
    uStack_140 = func_0x0040ab00(uStack_1a0);
    puStack_148 = &UNK_00c42360;
    auVar3 = func_0x004cc9c0(&UNK_00d57ad4,0xab,&puStack_168,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  else {
    cVar1 = func_0x009c8980(puStack0000000000000008,iStack0000000000000010,iVar2,&uStack_138);
    if (cVar1 != '\0') {
      return;
    }
    uStack_190 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_198 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d3e64c,0x69,&puStack_198,1,1);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  }
  func_0x009bf280(puStack0000000000000008,iStack0000000000000010,uStack_1a0);
  return;
}

