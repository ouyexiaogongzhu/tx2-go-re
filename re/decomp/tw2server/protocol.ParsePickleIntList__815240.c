
undefined1  [32] func_815240(char *param_1,uint param_2,undefined8 param_3)

{
  byte bVar1;
  ushort uVar2;
  int extraout_RAX;
  int extraout_RAX_00;
  int extraout_RAX_01;
  char *extraout_RAX_02;
  uint uVar5;
  uint extraout_RCX_02;
  undefined8 extraout_RCX_03;
  uint uVar6;
  undefined1 auVar3 [32];
  uint extraout_RCX;
  uint extraout_RCX_00;
  uint extraout_RCX_01;
  int extraout_RBX;
  int extraout_RBX_00;
  int extraout_RBX_01;
  undefined1 auVar4 [32];
  uint extraout_RBX_02;
  uint extraout_RBX_03;
  uint extraout_RBX_04;
  uint extraout_RBX_05;
  uint extraout_RBX_06;
  uint extraout_RBX_07;
  uint extraout_RBX_08;
  uint extraout_RBX_09;
  uint extraout_RBX_10;
  undefined1 *puVar7;
  undefined1 *unaff_RBP;
  uint uVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  uint extraout_R8;
  uint extraout_R8_00;
  uint extraout_R8_01;
  uint uVar12;
  uint extraout_R9;
  uint extraout_R9_00;
  uint extraout_R10;
  uint extraout_R10_00;
  int unaff_R14;
  
  do {
    puVar7 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < register0x00000020) {
      puVar7 = (undefined1 *)((int)register0x00000020 + -0x68);
      *(undefined1 **)((int)register0x00000020 + -8) = unaff_RBP;
      unaff_RBP = (undefined1 *)((int)register0x00000020 + -8);
      *(char **)((int)register0x00000020 + 8) = param_1;
      if (((((int)param_2 < 6) || (*param_1 != -0x80)) || (param_1[1] != '\x02')) ||
         (((param_1[2] != ']' || (param_1[3] != 'q')) || (param_1[4] != '\0')))) {
        return ZEXT832(0);
      }
      if (param_1[5] == '.') {
        auVar3._0_24_ = ZEXT824(0x19d6fb8);
        auVar3._24_8_ = 1;
        return auVar3;
      }
      if (param_1[5] != '(') {
        return ZEXT832(0);
      }
      *(uint *)((int)register0x00000020 + 0x10) = param_2;
      *(char **)((int)register0x00000020 + 8) = param_1;
      uVar5 = 6;
      uVar6 = 0;
      uVar8 = 0;
      iVar9 = 0;
LAB_008152ef:
      while( true ) {
        if ((int)param_2 <= (int)uVar5) {
          return ZEXT832(0);
        }
        if (param_2 <= uVar5) goto LAB_008155ff;
        *(uint *)((int)register0x00000020 + -0x20) = uVar5;
        *(uint *)((int)register0x00000020 + -0x10) = uVar8;
        bVar1 = param_1[uVar5];
        if (0x4b < bVar1) break;
        if (bVar1 == 0x4a) {
          uVar11 = uVar5 + 4;
          if ((int)param_2 <= (int)uVar11) {
            return ZEXT832(0);
          }
          uVar12 = uVar5 + 1;
          if (param_2 <= uVar12) goto LAB_008155f4;
          uVar12 = uVar5 + 2;
          if (param_2 <= uVar12) goto LAB_008155e9;
          uVar12 = uVar5 + 3;
          if (param_2 <= uVar12) goto LAB_008155de;
          if (param_2 <= uVar11) goto LAB_008155d3;
          iVar10 = (int)*(sdword *)(param_1 + uVar5 + 1);
          uVar11 = uVar8 + 1;
          if (uVar6 < uVar11) {
            *(int *)((int)register0x00000020 + -0x18) = iVar10;
            *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8153a5;
            func_0x0044b020(&UNK_00c42360,iVar9,uVar8,uVar6,uVar11);
            uVar11 = extraout_RBX + 1;
            param_2 = *(uint *)((int)register0x00000020 + 0x10);
            uVar8 = *(uint *)((int)register0x00000020 + -0x10);
            iVar10 = *(int *)((int)register0x00000020 + -0x18);
            param_1 = *(char **)((int)register0x00000020 + 8);
            uVar5 = *(uint *)((int)register0x00000020 + -0x20);
            uVar6 = extraout_RCX;
            iVar9 = extraout_RAX;
          }
          *(int *)(iVar9 + uVar8 * 8) = iVar10;
          uVar5 = uVar5 + 5;
          uVar8 = uVar11;
        }
        else {
          if (bVar1 != 0x4b) {
LAB_00815581:
            return ZEXT832(0);
          }
          uVar11 = uVar5 + 1;
          if ((int)param_2 <= (int)uVar11) {
            return ZEXT832(0);
          }
          if (param_2 <= uVar11) goto LAB_008155c8;
          uVar11 = uVar8 + 1;
          uVar12 = (uint)(byte)param_1[uVar5 + 1];
          if (uVar6 < uVar11) {
            *(uint *)((int)register0x00000020 + -0x18) = uVar12;
            *(undefined8 *)((int)register0x00000020 + -0x70) = 0x815425;
            func_0x0044b020(&UNK_00c42360,iVar9,uVar8,uVar6,uVar11);
            uVar11 = extraout_RBX_00 + 1;
            param_2 = *(uint *)((int)register0x00000020 + 0x10);
            uVar8 = *(uint *)((int)register0x00000020 + -0x10);
            uVar12 = *(uint *)((int)register0x00000020 + -0x18);
            param_1 = *(char **)((int)register0x00000020 + 8);
            uVar5 = *(uint *)((int)register0x00000020 + -0x20);
            uVar6 = extraout_RCX_00;
            iVar9 = extraout_RAX_00;
          }
          *(uint *)(iVar9 + uVar8 * 8) = uVar12;
          uVar5 = uVar5 + 2;
          uVar8 = uVar11;
        }
      }
      if (bVar1 == 0x4d) {
        uVar11 = uVar5 + 2;
        if ((int)param_2 <= (int)uVar11) {
          return ZEXT832(0);
        }
        uVar12 = uVar5 + 1;
        if (param_2 <= uVar12) goto LAB_008155bd;
        if (param_2 <= uVar11) goto LAB_008155b2;
        uVar11 = uVar8 + 1;
        uVar2 = *(ushort *)(param_1 + uVar5 + 1);
        if (uVar6 < uVar11) {
          *(ushort *)((int)register0x00000020 + -0x22) = uVar2;
          *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8154c5;
          func_0x0044b020(&UNK_00c42360,iVar9,uVar8,uVar6,uVar11);
          uVar11 = extraout_RBX_01 + 1;
          param_2 = *(uint *)((int)register0x00000020 + 0x10);
          uVar8 = *(uint *)((int)register0x00000020 + -0x10);
          uVar2 = *(ushort *)((int)register0x00000020 + -0x22);
          param_1 = *(char **)((int)register0x00000020 + 8);
          uVar5 = *(uint *)((int)register0x00000020 + -0x20);
          uVar6 = extraout_RCX_01;
          iVar9 = extraout_RAX_01;
        }
        *(uint *)(iVar9 + uVar8 * 8) = (uint)uVar2;
        uVar5 = uVar5 + 3;
        uVar8 = uVar11;
        goto LAB_008152ef;
      }
      if (bVar1 != 0x65) goto LAB_00815581;
      uVar11 = uVar5 + 1;
      if ((int)param_2 <= (int)uVar11) {
LAB_00815555:
        return ZEXT832(0);
      }
      if (uVar11 < param_2) {
        if (param_1[uVar5 + 1] == '.') {
          auVar4._8_8_ = uVar8;
          auVar4._0_8_ = iVar9;
          auVar4._16_8_ = uVar6;
          auVar4._24_8_ = 1;
          return auVar4;
        }
        goto LAB_00815555;
      }
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155b2;
      func_0x00465340(uVar11,param_2,param_2);
      param_2 = extraout_RBX_02;
      uVar11 = extraout_R8;
LAB_008155b2:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155bd;
      func_0x00465340(uVar11,param_2,param_2);
      param_2 = extraout_RBX_03;
      uVar12 = extraout_R9;
LAB_008155bd:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155c8;
      func_0x00465340(uVar12,param_2,param_2);
      param_2 = extraout_RBX_04;
      uVar11 = extraout_R8_00;
LAB_008155c8:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155d3;
      func_0x00465340(uVar11,param_2,param_2);
      param_2 = extraout_RBX_05;
      uVar11 = extraout_R8_01;
LAB_008155d3:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155de;
      func_0x00465340(uVar11,param_2,param_2);
      param_2 = extraout_RBX_06;
      uVar12 = extraout_R10;
LAB_008155de:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155e9;
      func_0x00465340(uVar12,param_2,param_2);
      param_2 = extraout_RBX_07;
      uVar12 = extraout_R10_00;
LAB_008155e9:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155f4;
      func_0x00465340(uVar12,param_2,param_2);
      param_2 = extraout_RBX_08;
      uVar12 = extraout_R9_00;
LAB_008155f4:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x8155ff;
      func_0x00465340(uVar12,param_2,param_2);
      uVar5 = extraout_RCX_02;
      param_2 = extraout_RBX_09;
LAB_008155ff:
      *(undefined8 *)((int)register0x00000020 + -0x70) = 0x81560a;
      func_0x00465340(uVar5,param_2,param_2);
      param_1 = extraout_RAX_02;
      param_3 = extraout_RCX_03;
      param_2 = extraout_RBX_10;
    }
    *(char **)(puVar7 + 8) = param_1;
    *(uint *)(puVar7 + 0x10) = param_2;
    *(undefined8 *)(puVar7 + 0x18) = param_3;
    *(undefined8 *)(puVar7 + -8) = 0x81561f;
    func_0x00462c60();
    param_1 = *(char **)(puVar7 + 8);
    param_2 = *(uint *)(puVar7 + 0x10);
    param_3 = *(undefined8 *)(puVar7 + 0x18);
    register0x00000020 = (BADSPACEBASE *)puVar7;
  } while( true );
}


INFO  REPORT: Save succeeded for processed file: /tw2server.exe (HeadlessAnalyzer)  