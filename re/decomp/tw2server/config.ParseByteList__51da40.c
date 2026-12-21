
undefined1  [24] func_51da40(undefined8 param_1,undefined8 param_2,undefined1 param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  uint uVar3;
  undefined8 *puVar4;
  short *psVar5;
  undefined *extraout_RAX;
  undefined1 extraout_CL;
  uint uVar7;
  uint extraout_RCX;
  uint uVar8;
  undefined1 auVar6 [24];
  int iVar9;
  int iVar10;
  int extraout_RBX;
  undefined1 *puVar11;
  undefined1 *unaff_RBP;
  undefined *puVar12;
  int unaff_R14;
  bool bVar13;
  undefined1 auVar14 [16];
  
code_r0x0051da40:
  auVar14._8_8_ = param_2;
  auVar14._0_8_ = param_1;
  puVar11 = (undefined1 *)register0x00000020;
  if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
    *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
    unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(undefined1 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -0x88) = 0x51da85;
    auVar14 = func_0x004dcb20(param_1,param_2,&UNK_0100fed0,1,0,0xffffffffffffffff);
    puVar4 = auVar14._0_8_;
    puVar11 = (undefined1 *)((int)register0x00000020 + -0x80);
    if (auVar14._8_8_ == 0) {
      uVar3 = 0;
      uVar7 = 0;
      puVar12 = &runtime_zerobase;
LAB_0051daa9:
      auVar6._8_8_ = uVar7;
      auVar6._0_8_ = puVar12;
      auVar6._16_8_ = uVar3;
      return auVar6;
    }
    *(int *)((int)register0x00000020 + -0x40) = auVar14._8_8_;
    iVar9 = 0;
    uVar7 = 0;
    uVar3 = 0;
    puVar12 = &runtime_zerobase;
    do {
      *(int *)((int)register0x00000020 + -0x20) = iVar9;
      *(undefined8 **)((int)register0x00000020 + -0x10) = puVar4;
      *(undefined **)((int)register0x00000020 + -0x18) = puVar12;
      *(uint *)((int)register0x00000020 + -0x30) = uVar3;
      *(uint *)((int)register0x00000020 + -0x38) = uVar7;
      uVar1 = *puVar4;
      uVar2 = puVar4[1];
      *(undefined8 *)((int)register0x00000020 + -0x88) = 0x51daf9;
      auVar14 = func_0x004df1c0(uVar1,uVar2);
      uVar7 = auVar14._8_8_;
      psVar5 = auVar14._0_8_;
      if (uVar7 == 0) {
        uVar3 = *(uint *)((int)register0x00000020 + -0x30);
        puVar12 = *(undefined **)((int)register0x00000020 + -0x18);
        uVar7 = *(uint *)((int)register0x00000020 + -0x38);
      }
      else {
        if ((int)uVar7 < 2) {
          bVar13 = false;
        }
        else {
          bVar13 = *psVar5 == 0x7830;
        }
        if (bVar13) {
          bVar13 = true;
        }
        else if ((int)uVar7 < 2) {
          bVar13 = false;
        }
        else {
          bVar13 = *psVar5 == 0x5830;
        }
        if (bVar13) {
          if (uVar7 < 2) goto LAB_0051dc8c;
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x51db90;
          auVar14 = func_0x00472de0((int)psVar5 + (uint)((dword)((int)-(uVar7 - 2) >> 0x3f) & 2),
                                    uVar7 - 2,0x10,0x40);
        }
        else {
          *(undefined8 *)((int)register0x00000020 + -0x88) = 0x51dba5;
          auVar14 = func_0x00472de0(psVar5,uVar7,10,0x40);
        }
        iVar9 = auVar14._0_8_;
        if (auVar14._8_8_ == 0) {
          if ((iVar9 < (int)(uint)(dword)(*(byte *)((int)register0x00000020 + 0x18) ^ 1)) ||
             (0xff < iVar9)) {
            uVar3 = *(uint *)((int)register0x00000020 + -0x30);
            puVar12 = *(undefined **)((int)register0x00000020 + -0x18);
            uVar7 = *(uint *)((int)register0x00000020 + -0x38);
          }
          else {
            puVar12 = *(undefined **)((int)register0x00000020 + -0x18);
            uVar8 = *(uint *)((int)register0x00000020 + -0x38);
            for (iVar10 = 0; iVar10 < (int)uVar8; iVar10 = iVar10 + 1) {
              if (*(int *)(puVar12 + iVar10 * 8) == iVar9) {
                uVar3 = *(uint *)((int)register0x00000020 + -0x30);
                uVar7 = uVar8;
                goto LAB_0051dc51;
              }
            }
            uVar7 = uVar8 + 1;
            uVar3 = *(uint *)((int)register0x00000020 + -0x30);
            if (uVar3 < uVar7) {
              *(int *)((int)register0x00000020 + -0x28) = iVar9;
              *(undefined8 *)((int)register0x00000020 + -0x88) = 0x51dc30;
              func_0x0044b020(&UNK_00c42360);
              uVar7 = extraout_RBX + 1;
              iVar9 = *(int *)((int)register0x00000020 + -0x28);
              uVar8 = *(uint *)((int)register0x00000020 + -0x38);
              puVar12 = extraout_RAX;
              uVar3 = extraout_RCX;
            }
            *(int *)(puVar12 + uVar8 * 8) = iVar9;
          }
        }
        else {
          uVar3 = *(uint *)((int)register0x00000020 + -0x30);
          puVar12 = *(undefined **)((int)register0x00000020 + -0x18);
          uVar7 = *(uint *)((int)register0x00000020 + -0x38);
        }
      }
LAB_0051dc51:
      iVar9 = *(int *)((int)register0x00000020 + -0x20) + 1;
      if (*(int *)((int)register0x00000020 + -0x40) <= iVar9) goto LAB_0051daa9;
      puVar4 = (undefined8 *)(*(int *)((int)register0x00000020 + -0x10) + 0x10);
    } while( true );
  }
  goto LAB_0051dc9a;
LAB_0051dc8c:
  *(undefined8 *)((int)register0x00000020 + -0x88) = 0x51dc99;
  auVar14 = func_0x00465400(2,uVar7,uVar7);
  param_3 = extraout_CL;
LAB_0051dc9a:
  *(undefined1 (*) [16])(puVar11 + 8) = auVar14;
  puVar11[0x18] = param_3;
  *(undefined8 *)(puVar11 + -8) = 0x51dcad;
  func_0x00462c60();
  param_1 = *(undefined8 *)(puVar11 + 8);
  param_2 = *(undefined8 *)(puVar11 + 0x10);
  param_3 = puVar11[0x18];
  register0x00000020 = (BADSPACEBASE *)puVar11;
  goto code_r0x0051da40;
}

