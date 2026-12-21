
undefined1  [32] func_9eada0(byte *param_1,int param_2,int param_3)

{
  byte bVar1;
  byte bVar2;
  byte *extraout_RAX;
  undefined1 auVar3 [32];
  int iVar6;
  undefined1 auVar4 [32];
  int extraout_RCX;
  uint uVar7;
  int extraout_RBX;
  undefined1 auVar5 [32];
  uint extraout_RSI;
  uint uVar8;
  int unaff_R14;
  undefined1 uStack0000000000000000;
  byte *pbStack0000000000000008;
  
  while (pbStack0000000000000008 = param_1,
        &uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
    param_1 = pbStack0000000000000008;
  }
  if (param_2 < 2) goto LAB_009eade5;
  if (*param_1 == 0) goto LAB_009eade5;
  uVar8 = param_2 - 1;
  if (*param_1 != uVar8) goto LAB_009eade5;
  if (param_2 == 1) goto LAB_009eade5;
  uVar7 = 0;
  do {
    if ((int)uVar8 <= (int)uVar7) {
      auVar5._0_16_ = func_7663c0(param_1 + 1,uVar8,param_3 + -1);
      auVar5._16_8_ = 0;
      auVar5._24_8_ = 1;
      return auVar5;
    }
    if ((param_1[uVar7 + 1] == 0) || (param_1[uVar7 + 1] < 0x20)) {
LAB_009eade5:
      if (param_2 < 5) {
        return ZEXT832(0);
      }
      uVar7 = (uint)((dword)(-(param_3 + -4) >> 0x3f) & 4);
      if (param_2 != 4) {
        bVar1 = param_1[uVar7];
        if ((bVar1 != 0) && (uVar8 = param_2 - 5, bVar1 == uVar8)) {
          if (param_2 != 5) {
            iVar6 = 0;
            while( true ) {
              if ((int)uVar8 <= iVar6) {
                auVar4._0_16_ =
                     func_7663c0(param_1 + ((dword)(-(param_3 + -5) >> 0x3f) & 1) + uVar7,uVar8,
                                 param_3 + -5);
                auVar4._16_8_ = 0;
                auVar4._24_8_ = 1;
                return auVar4;
              }
              bVar2 = (param_1 + ((dword)(-(param_3 + -5) >> 0x3f) & 1) + uVar7)[iVar6];
              if ((bVar2 == 0) || (bVar2 < 0x20)) break;
              iVar6 = iVar6 + 1;
            }
          }
        }
        if (param_2 == 8) {
          auVar3[0x11] = param_1[uVar7 + 1];
          auVar3[0x10] = bVar1;
          auVar3._18_2_ = *(undefined2 *)(param_1 + uVar7 + 2);
          auVar3._0_16_ = ZEXT816(0);
          auVar3._20_4_ = 0;
          auVar3._24_8_ = 1;
          return auVar3;
        }
        return ZEXT832(0);
      }
      func_0x00465340(0,4,0);
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX;
      uVar8 = extraout_RSI;
    }
    uVar7 = uVar7 + 1;
  } while( true );
}

