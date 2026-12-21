
int func_803520(undefined8 param_1,int param_2,undefined8 param_3)

{
  double dVar1;
  undefined4 *puVar2;
  uint uVar3;
  int iVar4;
  bool bVar5;
  undefined8 *puVar6;
  int iVar7;
  undefined8 extraout_RAX;
  undefined8 extraout_RCX;
  uint uVar8;
  int iVar9;
  int extraout_RBX;
  int extraout_RBX_00;
  uint extraout_RBX_01;
  uint uVar10;
  int extraout_RBX_02;
  undefined1 *unaff_RBP;
  uint extraout_R8;
  int unaff_R14;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      if (param_2 < 0x1c) {
        return 0;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x48) = 0x803565;
      puVar6 = (undefined8 *)func_0x0040d440(&UNK_00cac1a0);
      puVar6[1] = 10;
      *puVar6 = &UNK_00cd6cb6;
      puVar2 = *(undefined4 **)((int)register0x00000020 + 8);
      *(undefined4 *)(puVar6 + 2) = *puVar2;
      uVar3 = *(uint *)((int)register0x00000020 + 0x10);
      uVar10 = uVar3 - 4;
      if (3 < uVar10) {
        *(undefined4 *)((int)puVar6 + 0x14) = puVar2[1];
        iVar4 = *(int *)((int)register0x00000020 + 0x18);
        for (iVar7 = 0; iVar7 < 3; iVar7 = iVar7 + 1) {
          iVar9 = iVar7 * 4;
          uVar10 = iVar9 + 8;
          uVar8 = uVar3;
          if (uVar3 < uVar10) goto LAB_00803725;
          uVar8 = (uVar3 + iVar7 * -4) - 8;
          if (uVar8 < 4) goto LAB_00803713;
          puVar6[iVar7 + 3] =
               (double)*(float *)((int)puVar2 + (-(iVar4 + iVar7 * -4 + -8) >> 0x3f & uVar10));
        }
        *(undefined8 **)((int)register0x00000020 + -0x10) = puVar6;
        *(undefined1 *)(puVar6 + 9) = *(undefined1 *)(puVar2 + 5);
        *(undefined1 *)((int)puVar6 + 0x49) = *(undefined1 *)((int)puVar2 + 0x15);
        *(undefined8 *)((int)register0x00000020 + -0x48) = 0x803638;
        func_0x00465cc0((undefined1 *)((int)register0x00000020 + -0x28),puVar6 + 3,0x18);
        bVar5 = true;
        for (iVar7 = 0; iVar7 < 3; iVar7 = iVar7 + 1) {
          dVar1 = *(double *)((int)register0x00000020 + iVar7 * 8 + -0x28);
          if (((1.79769313486232e+308 < dVar1) || (dVar1 < -1.79769313486232e+308)) ||
             (1000000.0 <= ABS(dVar1))) {
            bVar5 = false;
          }
        }
        if (!bVar5) {
          return 0;
        }
        uVar8 = *(uint *)((int)register0x00000020 + 0x10);
        if (3 < uVar8 - 0x14) {
          iVar7 = *(int *)((int)register0x00000020 + 8);
          iVar4 = *(int *)((int)register0x00000020 + -0x10);
          *(double *)(iVar4 + 0x30) = (double)*(float *)(iVar7 + 0x14);
          if (3 < uVar8 - 0x18) {
            *(double *)(iVar4 + 0x38) = (double)*(float *)(iVar7 + 0x18);
            *(undefined4 *)(iVar4 + 0x40) = *(undefined4 *)(iVar7 + 0x14);
            *(undefined4 *)(iVar4 + 0x44) = *(undefined4 *)(iVar7 + 0x18);
            return iVar4;
          }
          *(undefined8 *)((int)register0x00000020 + -0x48) = 0x803709;
          func_0x00465340(3);
        }
        *(undefined8 *)((int)register0x00000020 + -0x48) = 0x803713;
        func_0x00465340(3);
        iVar9 = extraout_RBX;
LAB_00803713:
        *(undefined8 *)((int)register0x00000020 + -0x48) = 0x803725;
        func_0x00465340(3,iVar9,uVar8);
        iVar9 = extraout_RBX_00;
        uVar10 = extraout_R8;
LAB_00803725:
        *(undefined8 *)((int)register0x00000020 + -0x48) = 0x803730;
        func_0x00465400(uVar10,iVar9,uVar8);
        uVar10 = extraout_RBX_01;
      }
      *(undefined8 *)((int)register0x00000020 + -0x48) = 0x80373d;
      func_0x00465340(3,uVar10,uVar10);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x40);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_02;
    }
    *(undefined8 *)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x803752;
    func_0x00462c60();
    param_1 = *(undefined8 *)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
  } while( true );
}

