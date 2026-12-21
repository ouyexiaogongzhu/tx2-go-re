
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [24] func_766620(int param_1,int param_2)

{
  code *pcVar1;
  uint uVar2;
  undefined8 uVar3;
  int *piVar4;
  undefined8 *puVar5;
  undefined8 extraout_RAX;
  undefined8 extraout_RAX_00;
  int iVar9;
  undefined1 auVar6 [24];
  undefined8 extraout_RCX;
  undefined1 auVar7 [24];
  undefined8 extraout_RCX_00;
  undefined1 auVar8 [24];
  undefined8 extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined8 extraout_RBX_01;
  undefined1 *unaff_RBP;
  int unaff_R14;
  undefined1 auVar10 [16];
  
  do {
    auVar10._8_8_ = param_2;
    auVar10._0_8_ = param_1;
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(int *)((int)register0x00000020 + 8) = param_1;
      if (param_2 == 0) {
        return ZEXT824(0);
      }
      iVar9 = 0;
      while( true ) {
        if (param_2 <= iVar9) {
          *(undefined8 *)((int)register0x00000020 + -0x60) = 0x766854;
          func_0x0044efe0(0,param_1,param_2);
          auVar8._8_8_ = extraout_RBX_01;
          auVar8._0_8_ = extraout_RAX_00;
          auVar8._16_8_ = extraout_RCX_00;
          return auVar8;
        }
        if (0x7f < *(byte *)(param_1 + iVar9)) break;
        iVar9 = iVar9 + 1;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(int *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x766688;
      uVar3 = func_0x0040d440(&UNK_00c7fe20);
      *(undefined8 *)((int)register0x00000020 + -0x10) = uVar3;
      pcVar1 = *(code **)(_golang_org_x_text_encoding_simplifiedchinese_GBK + 0x20);
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7666a4;
      piVar4 = (int *)(*pcVar1)(_DAT_01964c78);
      *(int **)((int)register0x00000020 + -0x18) = piVar4;
      iVar9 = piVar4[1];
      pcVar1 = *(code **)(*piVar4 + 0x18);
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7666b9;
      (*pcVar1)(iVar9);
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7666cd;
      uVar3 = func_0x0044af40(&UNK_00c42ea0,0x1000,0x1000);
      *(undefined8 *)((int)register0x00000020 + -0x20) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7666e6;
      uVar3 = func_0x0044af40(&UNK_00c42ea0,0x1000,0x1000);
      *(undefined8 *)((int)register0x00000020 + -0x28) = uVar3;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7666f7;
      puVar5 = (undefined8 *)func_0x0040d440(&UNK_00c9f280);
      *puVar5 = &go_itab__bytes_Buffer_io_Writer;
      if (_runtime_writeBarrier == 0) {
        puVar5[1] = *(undefined8 *)((int)register0x00000020 + -0x10);
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x766725;
        puVar5 = (undefined8 *)func_0x00464fc0();
      }
      puVar5[2] = &
                  go_itab__golang_org_x_text_encoding_Encoder_golang_org_x_text_transform_Transformer
      ;
      if (_runtime_writeBarrier == 0) {
        puVar5[3] = *(undefined8 *)((int)register0x00000020 + -0x18);
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x766752;
        puVar5 = (undefined8 *)func_0x00465000();
      }
      puVar5[5] = 0x1000;
      puVar5[6] = 0x1000;
      if (_runtime_writeBarrier == 0) {
        puVar5[4] = *(undefined8 *)((int)register0x00000020 + -0x20);
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x766785;
        puVar5 = (undefined8 *)func_0x00465000();
      }
      puVar5[8] = 0x1000;
      puVar5[9] = 0x1000;
      if (_runtime_writeBarrier == 0) {
        puVar5[7] = *(undefined8 *)((int)register0x00000020 + -0x28);
      }
      else {
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7667b7;
        puVar5 = (undefined8 *)func_0x00465000();
      }
      *(undefined8 **)((int)register0x00000020 + -0x30) = puVar5;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7667d5;
      func_0x00497a40(&go_itab__golang_org_x_text_transform_Writer_io_Writer,puVar5,
                      *(undefined8 *)((int)register0x00000020 + 8),
                      *(undefined8 *)((int)register0x00000020 + 0x10));
      *(undefined8 *)((int)register0x00000020 + -0x38) = extraout_RBX;
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x7667e5;
      func_0x00763220(*(undefined8 *)((int)register0x00000020 + -0x30));
      if (*(int *)((int)register0x00000020 + -0x38) != 0) {
        *(undefined8 *)((int)register0x00000020 + -0x60) = 0x76683d;
        func_0x007668a0(*(undefined8 *)((int)register0x00000020 + 8),
                        *(undefined8 *)((int)register0x00000020 + 0x10));
        auVar7._8_8_ = extraout_RBX_00;
        auVar7._0_8_ = extraout_RAX;
        auVar7._16_8_ = extraout_RCX;
        return auVar7;
      }
      piVar4 = *(int **)((int)register0x00000020 + -0x10);
      uVar2 = piVar4[3];
      if (uVar2 <= (uint)piVar4[1]) {
        auVar6._8_8_ = piVar4[1] - uVar2;
        auVar6._0_8_ = (uVar2 & (int)-(piVar4[2] - uVar2) >> 0x3f) + *piVar4;
        auVar6._16_8_ = piVar4[2] - uVar2;
        return auVar6;
      }
      *(undefined8 *)((int)register0x00000020 + -0x60) = 0x766865;
      auVar10 = func_0x00465400();
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x58);
    }
    *(undefined1 (*) [16])((int)register0x00000020 + 8) = auVar10;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x766875;
    func_0x00462c60();
    param_1 = *(int *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
  } while( true );
}

