
char * func_803780(char *param_1,int param_2,undefined8 param_3)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  char *extraout_RAX;
  undefined8 extraout_RCX;
  int iVar4;
  int extraout_RBX;
  int iVar5;
  int extraout_RBX_00;
  undefined1 *unaff_RBP;
  uint extraout_RSI;
  uint uVar6;
  int iVar7;
  uint extraout_R8;
  uint uVar8;
  int unaff_R14;
  double dVar9;
  
  do {
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(char **)((int)register0x00000020 + 8) = param_1;
      if (((param_2 < 0x15) || (*param_1 != -0x48)) || (param_1[1] != '\x0f')) {
        return (char *)0x0;
      }
      *(int *)((int)register0x00000020 + 0x10) = param_2;
      *(char **)((int)register0x00000020 + 8) = param_1;
      *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
      *(undefined8 *)((int)register0x00000020 + -0x20) = 0x8037cc;
      pcVar3 = (char *)func_0x0040d440(&UNK_00c83de0);
      iVar2 = *(int *)((int)register0x00000020 + 8);
      cVar1 = *(char *)(iVar2 + 8);
      *pcVar3 = cVar1;
      if (cVar1 == '\x02') {
        iVar4 = 9;
      }
      else {
        if (cVar1 != '\x03') {
          return pcVar3;
        }
        iVar4 = 0x11;
      }
      uVar6 = *(uint *)((int)register0x00000020 + 0x10);
      if ((int)uVar6 < iVar4 + 0xc) {
        return pcVar3;
      }
      iVar5 = *(int *)((int)register0x00000020 + 0x18);
      iVar7 = 0;
      while( true ) {
        if (2 < iVar7) {
          pcVar3[0x20] = '\x01';
          return pcVar3;
        }
        uVar8 = iVar4 + iVar7 * 4;
        if (uVar6 < uVar8) goto LAB_008038e5;
        if (uVar6 - uVar8 < 4) break;
        dVar9 = (double)*(float *)(iVar2 + (uVar8 & (int)(uVar8 - iVar5) >> 0x3f));
        *(double *)(pcVar3 + iVar7 * 8 + 8) = dVar9;
        if (((1.79769313486232e+308 < dVar9) || (dVar9 < -1.79769313486232e+308)) ||
           (1000000.0 <= ABS(dVar9))) {
          return pcVar3;
        }
        iVar7 = iVar7 + 1;
      }
      *(undefined8 *)((int)register0x00000020 + -0x20) = 0x8038e5;
      func_0x00465340(3,iVar5,uVar6 - uVar8);
      iVar5 = extraout_RBX;
      uVar6 = extraout_RSI;
      uVar8 = extraout_R8;
LAB_008038e5:
      *(undefined8 *)((int)register0x00000020 + -0x20) = 0x8038f0;
      func_0x00465400(uVar8,iVar5,uVar6);
      register0x00000020 = (BADSPACEBASE *)((int)register0x00000020 + -0x18);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_00;
    }
    *(char **)((int)register0x00000020 + 8) = param_1;
    *(int *)((int)register0x00000020 + 0x10) = param_2;
    *(undefined8 *)((int)register0x00000020 + 0x18) = param_3;
    *(undefined8 *)((int)register0x00000020 + -8) = 0x803905;
    func_0x00462c60();
    param_1 = *(char **)((int)register0x00000020 + 8);
    param_2 = *(int *)((int)register0x00000020 + 0x10);
    param_3 = *(undefined8 *)((int)register0x00000020 + 0x18);
  } while( true );
}

