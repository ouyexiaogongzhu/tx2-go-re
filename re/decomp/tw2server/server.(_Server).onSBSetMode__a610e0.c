
void func_a610e0(undefined8 *param_1,int param_2,char *param_3,int param_4)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  int extraout_RAX;
  uint uVar5;
  int iVar6;
  uint extraout_RCX;
  char *pcVar7;
  char extraout_BL;
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 uVar8;
  int iVar9;
  int extraout_RBX_01;
  uint uVar10;
  uint uVar11;
  int unaff_R14;
  undefined1 auVar12 [16];
  undefined1 auVar13 [16];
  undefined1 auVar14 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  char *pcStack0000000000000018;
  int iStack0000000000000020;
  undefined8 uStack_140;
  undefined8 uStack_138;
  undefined8 uStack_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined4 *puStack_118;
  int iStack_110;
  undefined *puStack_108;
  undefined *puStack_100;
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
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined *puStack_70;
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
  pcStack0000000000000018 = param_3;
  iStack0000000000000010 = param_2;
  iStack0000000000000020 = param_4;
  while (&uStack_140 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  puStack_108 = &UNK_00c42360;
  puStack_100 = &UNK_0100fdd8;
  auVar12 = func_0x004cc9c0(&UNK_00cf9ff4,0x1f,&puStack_108,1);
  auVar12._8_8_ = auVar12._8_8_;
  uStack_120 = auVar12._0_8_;
  if (iStack0000000000000010 == 0) {
    return;
  }
  if (iStack0000000000000020 == 0) {
    uStack_a0 = func_0x0040ab80();
    puStack_a8 = &UNK_00c42c20;
    uStack_90 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_98 = &UNK_00c42c20;
    uStack_80 = func_0x0040ab00(iStack0000000000000020);
    puStack_88 = &UNK_00c42360;
    puStack_78 = &UNK_00c42360;
    puStack_70 = &UNK_0100fc98;
    auVar12 = func_0x004cc9c0(&UNK_00d21c4a,0x47,&puStack_a8,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  if (1 < iStack0000000000000020) {
    uVar5 = iStack0000000000000020 << 1;
    iVar4 = func_0x0044af40(&UNK_00c42ea0,0);
    iVar6 = iStack0000000000000020;
    pcVar7 = pcStack0000000000000018;
    uVar10 = 0;
    for (iVar9 = 0; iVar9 < iVar6; iVar9 = iVar9 + 1) {
      uVar11 = uVar10 + 2;
      uVar2 = (&UNK_00cde343)[(byte)pcVar7[iVar9] >> 4];
      uVar3 = (&UNK_00cde343)[(byte)pcVar7[iVar9] & 0xf];
      if (uVar5 < uVar11) {
        func_0x0044b020(&UNK_00c42ea0,iVar4,uVar10,uVar5,uVar11);
        uVar11 = extraout_RBX_01 + 2;
        iVar4 = extraout_RAX;
        iVar6 = iStack0000000000000020;
        pcVar7 = pcStack0000000000000018;
        uVar5 = extraout_RCX;
      }
      *(undefined1 *)(iVar4 + uVar10) = uVar2;
      *(undefined1 *)(iVar4 + 1 + uVar10) = uVar3;
      uVar10 = uVar11;
    }
    auVar12 = func_0x0044ee40(0,iVar4,uVar10);
    uStack_128 = auVar12._0_8_;
    uStack_a0 = func_0x0040ab80(uStack_120,auVar12._8_8_);
    puStack_a8 = &UNK_00c42c20;
    uStack_90 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_98 = &UNK_00c42c20;
    uStack_80 = func_0x0040ab00(iStack0000000000000020);
    puStack_88 = &UNK_00c42360;
    puStack_70 = (undefined *)func_0x0040ab80(uStack_128,auVar12._8_8_);
    puStack_78 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d271e5,0x4d,&puStack_a8,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
  }
  iStack_110 = func_0x00af7480(puStack0000000000000008,
                               *(undefined8 *)(iStack0000000000000010 + 0xc0),
                               *(undefined8 *)(iStack0000000000000010 + 200));
  if ((extraout_BL == '\0') || (iStack_110 == 0)) {
    uStack_f0 = func_0x0040ab80(uStack_120,auVar12._8_8_);
    puStack_f8 = &UNK_00c42c20;
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_e8 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d15239,0x37,&puStack_f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  puStack_118 = (undefined4 *)func_0x00a5ef20(puStack0000000000000008,iStack0000000000000010);
  if (puStack_118 == (undefined4 *)0x0) {
    uStack_f0 = func_0x0040ab80(uStack_120,auVar12._8_8_);
    puStack_f8 = &UNK_00c42c20;
    uStack_e0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_e8 = &UNK_00c42c20;
    auVar12 = func_0x004cc9c0(&UNK_00d2836f,0x4e,&puStack_f8,2,2);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_110,&UNK_00cf1a20,0x1a,
                    &UNK_00cf164f,0x19);
    return;
  }
  cVar1 = *pcStack0000000000000018;
  if (((cVar1 != '\0') && (cVar1 != '\x01')) && (cVar1 != '\x02')) {
    uStack_d0 = func_0x0040ab80(uStack_120,auVar12._8_8_);
    puStack_d8 = &UNK_00c42c20;
    uStack_c0 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_c8 = &UNK_00c42c20;
    uStack_b0 = func_0x0040ab00(cVar1);
    puStack_b8 = &UNK_00c42360;
    auVar12 = func_0x004cc9c0(&UNK_00d2633d,0x4c,&puStack_d8,3,3);
    func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
    return;
  }
  func_0x00a60da0();
  uVar8 = extraout_RBX;
  if (cVar1 == '\x02') {
    func_0x00a60f20(puStack_118,0);
    uVar8 = extraout_RBX_00;
  }
  iVar4 = *(int *)(puStack_118 + 0x2c);
  auVar12._8_8_ = uVar8;
  auVar12._0_8_ = *(undefined8 *)(puStack_118 + 0x2a);
  if (iVar4 == 0) {
    auVar12 = func_0x00b08d20(*(undefined8 *)(puStack_118 + 6));
    iVar4 = auVar12._8_8_;
  }
  uStack_130 = auVar12._0_8_;
  if (cVar1 == '\0') {
    auVar13._8_8_ = 6;
    auVar13._0_8_ = &UNK_00cd3197;
  }
  else if (cVar1 == '\x01') {
    auVar13._8_8_ = 6;
    auVar13._0_8_ = &UNK_00cd35bd;
  }
  else if (cVar1 == '\x02') {
    auVar13._8_8_ = 6;
    auVar13._0_8_ = &UNK_00cd34c7;
  }
  else {
    puStack_100 = (undefined *)func_0x0040ab00(cVar1,auVar12._8_8_,puStack_118);
    puStack_108 = &UNK_00c42360;
    auVar13 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_108,1,1);
  }
  uStack_138 = auVar13._0_8_;
  func_0x0046562b();
  uStack_60 = func_0x0040ab80(uStack_120,auVar12._8_8_);
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040ab80(*(undefined8 *)(iStack_110 + 0x50),*(undefined8 *)(iStack_110 + 0x58))
  ;
  puStack_58 = &UNK_00c42c20;
  uStack_40 = func_0x0040ab80(uStack_130,iVar4);
  puStack_48 = &UNK_00c42c20;
  uStack_30 = func_0x0040aa80(*puStack_118);
  puStack_38 = &UNK_00c423e0;
  uStack_20 = func_0x0040ab80(uStack_138,auVar13._8_8_);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab00(cVar1);
  puStack_18 = &UNK_00c42360;
  auVar12 = func_0x004cc9c0(&UNK_00d27702,0x4d,&puStack_68,6,6);
  func_0x00530e00(*puStack0000000000000008,auVar12._0_8_,auVar12._8_8_);
  if (cVar1 == '\0') {
    auVar14._8_8_ = 6;
    auVar14._0_8_ = &UNK_00cd3197;
  }
  else if (cVar1 == '\x01') {
    auVar14._8_8_ = 6;
    auVar14._0_8_ = &UNK_00cd35bd;
  }
  else if (cVar1 == '\x02') {
    auVar14._8_8_ = 6;
    auVar14._0_8_ = &UNK_00cd34c7;
  }
  else {
    puStack_100 = (undefined *)func_0x0040ab00();
    puStack_108 = &UNK_00c42360;
    auVar14 = func_0x004cc9c0(&UNK_00cd6fa4,10,&puStack_108,1,1);
  }
  uStack_140 = auVar14._0_8_;
  uStack_f0 = func_0x0040ab80(uStack_130,iVar4);
  puStack_f8 = &UNK_00c42c20;
  uStack_e0 = func_0x0040ab80(uStack_140,auVar14._8_8_);
  puStack_e8 = &UNK_00c42c20;
  auVar12 = func_0x004cc9c0(&UNK_00cedfa4,0x18,&puStack_f8,2,2);
  func_0x00ae7be0(puStack0000000000000008,iStack0000000000000010,iStack_110,auVar12._0_8_,
                  auVar12._8_8_,&UNK_00cf164f,0x19);
  return;
}

