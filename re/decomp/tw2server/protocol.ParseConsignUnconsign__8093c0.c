
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [64] func_8093c0(undefined8 param_1,uint param_2,uint param_3)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  uint uVar5;
  byte *pbVar6;
  undefined8 extraout_RAX;
  char extraout_BL;
  int extraout_RBX;
  int extraout_RBX_00;
  uint extraout_RCX;
  bool bVar10;
  uint uVar11;
  int iVar12;
  uint extraout_RBX_01;
  undefined1 *unaff_RBP;
  int iVar13;
  uint uVar14;
  char *pcVar15;
  undefined1 auVar7 [64];
  undefined1 auVar8 [64];
  undefined1 auVar9 [64];
  uint extraout_RDI;
  uint extraout_R8;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar16 [16];
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x60)) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
      uVar11 = param_2;
      if (0x40 < (int)param_2) {
        uVar11 = 0x40;
      }
      auVar16._8_8_ = uVar11;
      auVar16._0_8_ = param_1;
      if (uVar11 <= param_3) {
        *(uint *)((int)register0x00000020 + -0x98) = param_2;
        *(uint *)((int)register0x00000020 + -0xb8) = uVar11;
        *(uint *)((int)register0x00000020 + 0x18) = param_3;
        *(undefined8 *)((int)register0x00000020 + 8) = param_1;
        *(uint *)((int)register0x00000020 + -0xa0) = uVar11 << 1;
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x80945d;
        iVar3 = func_0x0044af40(&UNK_00c42ea0,uVar11 << 1);
        iVar13 = *(int *)((int)register0x00000020 + -0xb8);
        uVar11 = *(uint *)((int)register0x00000020 + -0xa0);
        iVar2 = *(int *)((int)register0x00000020 + 8);
        uVar14 = 0;
        for (iVar12 = 0; iVar12 < iVar13; iVar12 = iVar12 + 1) {
          bVar1 = *(byte *)(iVar2 + iVar12);
          if (uVar11 <= uVar14) goto LAB_008098bb;
          *(undefined *)(iVar3 + uVar14) = (&UNK_00cde343)[bVar1 >> 4];
          uVar5 = uVar14 + 1;
          if (uVar11 <= uVar5) goto LAB_008098b0;
          *(undefined *)(uVar14 + 1 + iVar3) = (&UNK_00cde343)[bVar1 & 0xf];
          uVar14 = uVar14 + 2;
        }
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8094d7;
        auVar16 = func_0x0044ee40(0,iVar3,uVar11);
        *(undefined8 *)((int)register0x00000020 + -0x48) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x40) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x38) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x30) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x28) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x20) = in_XMM15_Qb;
        *(undefined8 *)((int)register0x00000020 + -0x18) = in_XMM15_Qa;
        *(undefined8 *)((int)register0x00000020 + -0x10) = in_XMM15_Qb;
        *(undefined1 (*) [16])((int)register0x00000020 + -0x18) = auVar16;
        uVar14 = *(uint *)((int)register0x00000020 + -0x98);
        if ((int)uVar14 < 3) {
          *(undefined8 *)((int)register0x00000020 + -0x88) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x80) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x78) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x70) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x68) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qb;
          *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qa;
          *(undefined8 *)((int)register0x00000020 + -0x50) = in_XMM15_Qb;
          *(undefined1 (*) [16])((int)register0x00000020 + -0x58) = auVar16;
          auVar8._0_48_ = ZEXT848(*(uint *)((int)register0x00000020 + -0x88));
          auVar8._48_8_ = auVar16._0_8_;
          auVar8._56_8_ = auVar16._8_8_;
          return auVar8;
        }
        uVar5 = uVar14 - 2;
        if (uVar5 < uVar14) break;
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8098b0;
        func_0x00465340();
        iVar12 = extraout_RBX;
        uVar5 = extraout_R8;
LAB_008098b0:
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8098bb;
        func_0x00465340(uVar5,iVar12,uVar11);
        iVar12 = extraout_RBX_00;
        uVar14 = extraout_RDI;
LAB_008098bb:
        *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8098c6;
        auVar16 = func_0x00465340(uVar14,iVar12,uVar11);
      }
      *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8098d1;
      func_0x004653c0(auVar16._0_8_,auVar16._8_8_,auVar16._8_8_);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0xe0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_01;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(uint *)((int)register0x00000020 + 0x10) = param_2;
    *(uint *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x8098e6;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(uint *)((int)register0x00000020 + 0x10);
    param_3 = *(uint *)((int)register0x00000020 + 0x18);
  } while( true );
  pcVar15 = *(char **)((int)register0x00000020 + 8);
  *(uint *)((int)register0x00000020 + -0x30) = (uint)(byte)pcVar15[uVar14 - 2];
  *(uint *)((int)register0x00000020 + -0x28) = (uint)(byte)pcVar15[uVar14 - 1];
  if (((_DAT_0197f5c8 != 6) || (*_tx2_internal_config_ConsignDbIDMode != 0x6b636170)) ||
     ((short)_tx2_internal_config_ConsignDbIDMode[1] != 0x6465)) {
    *(uint *)((int)register0x00000020 + -0xb0) = uVar5;
    if ((((int)uVar5 < 5) || (*pcVar15 != '\0')) ||
       ((pcVar15[1] != '\0' || ((pcVar15[2] != '\0' || (pcVar15[3] != '\0')))))) {
      iVar13 = *(int *)((int)register0x00000020 + 0x18);
    }
    else {
      iVar13 = *(int *)((int)register0x00000020 + 0x18) + -4;
      pcVar15 = pcVar15 + ((dword)(-iVar13 >> 0x3f) & 4);
      uVar5 = uVar14 - 6;
    }
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8095d2;
    uVar4 = func_0x00809900(pcVar15,uVar5,iVar13);
    if (extraout_BL != '\0') {
      *(undefined8 *)((int)register0x00000020 + -0x38) = uVar4;
      *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x8095ff;
      auVar16 = func_0x00477b60(uVar4,10);
      *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x809618;
      auVar16 = func_0x0044eaa0(0,&UNK_0100ff18,1,auVar16._0_8_,auVar16._8_8_);
      *(undefined1 (*) [16])((int)register0x00000020 + -0x48) = auVar16;
      if (*(int *)((int)register0x00000020 + -0x30) < 4) {
        bVar10 = *(int *)((int)register0x00000020 + -0x28) < 0x18;
      }
      else {
        bVar10 = false;
      }
      *(bool *)((int)register0x00000020 + -0x20) = bVar10;
      *(undefined8 *)((int)register0x00000020 + -0x88) =
           *(undefined8 *)((int)register0x00000020 + -0x48);
      *(undefined8 *)((int)register0x00000020 + -0x80) =
           *(undefined8 *)((int)register0x00000020 + -0x40);
      *(undefined8 *)((int)register0x00000020 + -0x78) =
           *(undefined8 *)((int)register0x00000020 + -0x38);
      *(undefined8 *)((int)register0x00000020 + -0x70) =
           *(undefined8 *)((int)register0x00000020 + -0x30);
      *(undefined8 *)((int)register0x00000020 + -0x68) =
           *(undefined8 *)((int)register0x00000020 + -0x28);
      *(undefined8 *)((int)register0x00000020 + -0x60) =
           *(undefined8 *)((int)register0x00000020 + -0x20);
      *(undefined8 *)((int)register0x00000020 + -0x58) =
           *(undefined8 *)((int)register0x00000020 + -0x18);
      *(undefined8 *)((int)register0x00000020 + -0x50) =
           *(undefined8 *)((int)register0x00000020 + -0x10);
      auVar7._41_7_ = 0;
      auVar7._0_41_ = *(undefined1 (*) [41])((int)register0x00000020 + -0x88);
      auVar7._48_8_ = *(undefined8 *)((int)register0x00000020 + -0x58);
      auVar7._56_8_ = *(undefined8 *)((int)register0x00000020 + -0x50);
      return auVar7;
    }
    uVar5 = *(uint *)((int)register0x00000020 + -0xb0);
    uVar14 = *(uint *)((int)register0x00000020 + -0x98);
    pcVar15 = *(char **)((int)register0x00000020 + 8);
  }
  if (((((int)uVar5 < 5) || (*pcVar15 != '\0')) || (pcVar15[1] != '\0')) ||
     ((pcVar15[2] != '\0' || (pcVar15[3] != '\0')))) {
    pbVar6 = *(byte **)((int)register0x00000020 + 8);
    iVar13 = *(int *)((int)register0x00000020 + 0x18);
  }
  else {
    iVar13 = *(int *)((int)register0x00000020 + 0x18) + -4;
    pbVar6 = (byte *)(pcVar15 + ((dword)(-iVar13 >> 0x3f) & 4));
    uVar5 = uVar14 - 6;
  }
  if ((0 < (int)uVar5) && ((uint)*pbVar6 == uVar5 - 1)) {
    pbVar6 = pbVar6 + ((dword)(-(iVar13 + -1) >> 0x3f) & 1);
    uVar5 = uVar5 - 1;
  }
  *(uint *)((int)register0x00000020 + -0xa8) = uVar5;
  *(byte **)((int)register0x00000020 + -0x90) = pbVar6;
  *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x809755;
  auVar16 = func_0x0044ee40(0,pbVar6,uVar5);
  *(undefined1 (*) [16])((int)register0x00000020 + -0x48) = auVar16;
  if (*(int *)((int)register0x00000020 + -0xa8) != 0) {
    for (iVar13 = 0; iVar13 < *(int *)((int)register0x00000020 + -0xa8); iVar13 = iVar13 + 1) {
      if (9 < (byte)(*(char *)(iVar13 + *(int *)((int)register0x00000020 + -0x90)) - 0x30U))
      goto LAB_008097d2;
    }
    *(undefined8 *)((int)register0x00000020 + -0xe8) = 0x80989e;
    uVar4 = func_0x00808940();
    *(undefined8 *)((int)register0x00000020 + -0x38) = uVar4;
  }
LAB_008097d2:
  if ((*(int *)((int)register0x00000020 + -0x40) == 0) ||
     (3 < *(int *)((int)register0x00000020 + -0x30))) {
    bVar10 = false;
  }
  else {
    bVar10 = *(int *)((int)register0x00000020 + -0x28) < 0x18;
  }
  *(bool *)((int)register0x00000020 + -0x20) = bVar10;
  *(undefined8 *)((int)register0x00000020 + -0x88) =
       *(undefined8 *)((int)register0x00000020 + -0x48);
  *(undefined8 *)((int)register0x00000020 + -0x80) =
       *(undefined8 *)((int)register0x00000020 + -0x40);
  *(undefined8 *)((int)register0x00000020 + -0x78) =
       *(undefined8 *)((int)register0x00000020 + -0x38);
  *(undefined8 *)((int)register0x00000020 + -0x70) =
       *(undefined8 *)((int)register0x00000020 + -0x30);
  *(undefined8 *)((int)register0x00000020 + -0x68) =
       *(undefined8 *)((int)register0x00000020 + -0x28);
  *(undefined8 *)((int)register0x00000020 + -0x60) =
       *(undefined8 *)((int)register0x00000020 + -0x20);
  *(undefined8 *)((int)register0x00000020 + -0x58) =
       *(undefined8 *)((int)register0x00000020 + -0x18);
  *(undefined8 *)((int)register0x00000020 + -0x50) =
       *(undefined8 *)((int)register0x00000020 + -0x10);
  auVar9._41_7_ = 0;
  auVar9._0_41_ = *(undefined1 (*) [41])((int)register0x00000020 + -0x88);
  auVar9._48_8_ = *(undefined8 *)((int)register0x00000020 + -0x58);
  auVar9._56_8_ = *(undefined8 *)((int)register0x00000020 + -0x50);
  return auVar9;
}

