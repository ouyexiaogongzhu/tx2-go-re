
void func_a32800(undefined8 *param_1,int param_2,uint *param_3,dword param_4,int param_5,int param_6
                ,undefined8 param_7)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  char extraout_BL;
  int extraout_RBX;
  uint extraout_RSI;
  int unaff_R14;
  undefined1 auVar7 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  uint *puStack0000000000000018;
  int iStack0000000000000028;
  undefined *puStack_168;
  undefined8 uStack_160;
  undefined *puStack_158;
  undefined8 uStack_150;
  undefined *puStack_148;
  undefined8 uStack_140;
  undefined *puStack_138;
  undefined8 uStack_130;
  undefined *puStack_128;
  undefined8 uStack_120;
  undefined *puStack_118;
  undefined8 uStack_110;
  undefined *puStack_108;
  undefined8 uStack_100;
  undefined *puStack_f8;
  undefined8 uStack_f0;
  undefined *puStack_e8;
  undefined8 uStack_e0;
  undefined *puStack_d8;
  undefined8 uStack_d0;
  undefined *puStack_c8;
  undefined8 uStack_c0;
  undefined *puStack_b8;
  undefined8 uStack_b0;
  undefined *puStack_a8;
  undefined8 uStack_a0;
  undefined *puStack_98;
  undefined *puStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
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
  undefined *puStack_10;
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000028 = param_5;
  while (&puStack_148 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (iStack0000000000000010 == 0) {
    return;
  }
  if (param_6 != 6) {
    uStack_110 = func_0x0040ab00(param_6);
    puStack_118 = &UNK_00c42360;
    uStack_100 = func_0x0040ac20(iStack0000000000000028,param_6,param_7);
    puStack_108 = &UNK_00c40180;
    uStack_f0 = func_0x0040ab00(*puStack0000000000000018);
    puStack_f8 = &UNK_00c42360;
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_e8 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d47c72,0x7a,&puStack_118,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  cVar1 = *(char *)(iStack0000000000000028 + 4);
  cVar2 = *(char *)(iStack0000000000000028 + 5);
  if (cVar1 != '\x02') {
    func_0x00465626();
    uStack_70 = func_0x0040ab80(*(undefined8 *)(extraout_RBX + 0xc0),
                                *(undefined8 *)(extraout_RBX + 200));
    puStack_78 = &UNK_00c42c20;
    uStack_60 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
    puStack_68 = &UNK_00c42c20;
    uStack_50 = func_0x0040ab00(*puStack0000000000000018);
    puStack_58 = &UNK_00c42360;
    uStack_40 = func_0x0040aa80(param_4);
    puStack_48 = &UNK_00c423e0;
    uStack_30 = func_0x0040ab00(cVar1);
    puStack_38 = &UNK_00c42360;
    uStack_20 = func_0x0040ab00(cVar2);
    puStack_28 = &UNK_00c42360;
    puStack_18 = &UNK_00c42360;
    puStack_10 = &UNK_0100fbe0;
    auVar7 = func_0x004cc9c0(&UNK_00d4d743,0x88,&puStack_78,7,7);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  iVar4 = func_0x00af7480(puStack0000000000000008,*(undefined8 *)(iStack0000000000000010 + 0xc0),
                          *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iVar4 == 0)) {
    uStack_160 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_168 = &UNK_00c42c20;
    uStack_150 = func_0x0040ab00(*puStack0000000000000018);
    puStack_158 = &UNK_00c42360;
    auVar7 = func_0x004cc9c0(&UNK_00d1e221,0x42,&puStack_168,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  iVar5 = func_0x007e3420(*puStack0000000000000018);
  if ((((iVar5 == 0) || (*(int *)(iVar5 + 0x98) != 6)) ||
      (**(sdword **)(iVar5 + 0x90) != 0x746e654d)) ||
     ((short)(*(sdword **)(iVar5 + 0x90))[1] != 0x726f)) {
    iVar5 = 0;
  }
  if (iVar5 == 0) {
    uStack_160 = func_0x0040ab00(*puStack0000000000000018);
    puStack_168 = &UNK_00c42360;
    uStack_150 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                 *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_158 = &UNK_00c42c20;
    auVar7 = func_0x004cc9c0(&UNK_00d22de5,0x48,&puStack_168,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
    return;
  }
  uVar6 = (param_4 & 0xffffff) - 0x210000;
  bVar3 = uVar6 < 0x1000;
  if (bVar3) {
    if (*puStack0000000000000018 == uVar6) {
      if (cVar2 == '\x01') {
        func_0x00a33140(puStack0000000000000008,iStack0000000000000010,iVar4,puStack0000000000000018
                        ,param_4,2);
      }
      else if (cVar2 == '\x02') {
        uStack_140 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                     *(undefined8 *)(iStack0000000000000010 + 200));
        puStack_148 = &UNK_00c42c20;
        uStack_130 = func_0x0040ab00(2);
        puStack_138 = &UNK_00c42360;
        uStack_120 = func_0x0040ab00(2);
        puStack_128 = &UNK_00c42360;
        auVar7 = func_0x004cc9c0(&UNK_00d47e5a,0x7a,&puStack_148,3,3);
        func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
      }
      else {
        uStack_110 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                     *(undefined8 *)(iStack0000000000000010 + 200));
        puStack_118 = &UNK_00c42c20;
        uStack_100 = func_0x0040ab00(cVar2);
        puStack_108 = &UNK_00c42360;
        uStack_f0 = func_0x0040ab00(*puStack0000000000000018);
        puStack_f8 = &UNK_00c42360;
        uStack_e0 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
        puStack_e8 = &UNK_00c42c20;
        auVar7 = func_0x004cc9c0(&UNK_00d221d6,0x47,&puStack_118,4,4);
        func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
      }
      return;
    }
  }
  else {
    uVar6 = 0;
  }
  func_0x0046562b();
  uStack_d0 = func_0x0040aa80(extraout_RSI & 0xffffffff);
  puStack_d8 = &UNK_00c423e0;
  uStack_c0 = func_0x0040ab80(puStack0000000000000018[8],puStack0000000000000018[9]);
  puStack_c8 = &UNK_00c42c20;
  uStack_b0 = func_0x0040ab00(*puStack0000000000000018);
  puStack_b8 = &UNK_00c42360;
  uStack_a0 = func_0x0040ab00(uVar6);
  puStack_a8 = &UNK_00c42360;
  puStack_98 = &UNK_00c40d60;
  puStack_90 = &runtime_staticuint64s + (uint)bVar3 * 8;
  uStack_80 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                              *(undefined8 *)(iStack0000000000000010 + 200));
  puStack_88 = &UNK_00c42c20;
  auVar7 = func_0x004cc9c0(&UNK_00d40379,0x6c,&puStack_d8,6,6);
  func_0x00530e00(*puStack0000000000000008,auVar7._0_8_,auVar7._8_8_);
  return;
}

