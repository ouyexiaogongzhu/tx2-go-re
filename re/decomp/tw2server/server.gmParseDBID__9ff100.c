
undefined1  [16] func_9ff100(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  char cVar2;
  undefined8 *puVar3;
  int iVar4;
  uint uVar5;
  undefined1 *puVar6;
  undefined8 unaff_RBP;
  uint uVar7;
  int unaff_R14;
  undefined1 auVar8 [16];
  undefined1 auVar9 [16];
  
  do {
    auVar8._8_8_ = param_2;
    auVar8._0_8_ = param_1;
    puVar6 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x10)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x10) = param_2;
      *(undefined8 *)((int)register0x00000020 + 8) = param_1;
      *(undefined1 **)((int)register0x00000020 + -0xa0) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x9ff151;
      auVar8 = func_0x0046599a();
      puVar6 = (undefined1 *)((int)register0x00000020 + -0x90);
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0xa0);
      puVar3 = (undefined8 *)((int)register0x00000020 + -0x58);
      iVar4 = 0;
      while( true ) {
        uVar7 = puVar3[1];
        uVar1 = *puVar3;
        if (auVar8._8_8_ < (int)uVar7) {
          cVar2 = '\0';
        }
        else {
          *(int *)((int)register0x00000020 + -0x68) = iVar4;
          *(undefined8 **)((int)register0x00000020 + -0x60) = puVar3;
          *(uint *)((int)register0x00000020 + -0x70) = uVar7;
          *(undefined8 *)((int)register0x00000020 + -0x98) = 0x9ff18c;
          cVar2 = func_0x004029c0(auVar8._0_8_,uVar1,uVar7);
          puVar3 = *(undefined8 **)((int)register0x00000020 + -0x60);
          iVar4 = *(int *)((int)register0x00000020 + -0x68);
          uVar7 = *(uint *)((int)register0x00000020 + -0x70);
          auVar8 = *(undefined1 (*) [16])((int)register0x00000020 + 8);
        }
        uVar5 = auVar8._8_8_;
        if (cVar2 != '\0') break;
        iVar4 = iVar4 + 1;
        if (4 < iVar4) {
          return ZEXT816(0);
        }
        puVar3 = puVar3 + 2;
      }
      if (uVar7 <= uVar5) {
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x9ff1ef;
        auVar8 = func_0x004df1c0(auVar8._0_8_ + (uVar7 & (int)-(uVar5 - uVar7) >> 0x3f),
                                 uVar5 - uVar7);
        *(undefined8 *)((int)register0x00000020 + -0x98) = 0x9ff1fe;
        auVar8 = func_0x00472de0(auVar8._0_8_,auVar8._8_8_,10,0x40);
        auVar9._0_8_ = auVar8._0_8_;
        if ((auVar8._8_8_ == 0) && (0 < auVar9._0_8_)) {
          auVar9._8_8_ = 1;
          return auVar9;
        }
        return ZEXT816(0);
      }
      *(undefined8 *)((int)register0x00000020 + -0x98) = 0x9ff23e;
      auVar8 = func_0x00465400(uVar7,uVar5,uVar5);
    }
    *(undefined1 (*) [16])(puVar6 + 8) = auVar8;
    *(undefined8 *)(puVar6 + -8) = 0x9ff24e;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar6 + 8);
    param_2 = *(undefined8 *)(puVar6 + 0x10);
    register0x00000020 = (BADSPACEBASE *)puVar6;
  } while( true );
}

