
void func_8089c0(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  byte bVar1;
  undefined8 uVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  undefined8 extraout_RAX;
  uint uVar6;
  undefined8 extraout_RCX;
  int iVar7;
  int iVar8;
  int extraout_RBX;
  undefined8 extraout_RBX_00;
  undefined1 *puVar9;
  undefined8 unaff_RBP;
  uint uVar10;
  uint extraout_RDI;
  int unaff_R14;
  undefined8 in_XMM15_Qa;
  undefined8 in_XMM15_Qb;
  undefined1 auVar11 [16];
  
  do {
    puVar9 = (undefined1 *)register0x00000020;
    if (*(undefined1 **)(unaff_R14 + 0x10) < (undefined1 *)((int)register0x00000020 + -0x170)) {
      *(undefined8 *)((int)register0x00000020 + -8) = unaff_RBP;
      *(undefined8 *)((int)register0x00000020 + 0x70) = param_3;
      *(undefined8 *)((int)register0x00000020 + 0x68) = param_2;
      *(undefined8 *)((int)register0x00000020 + 0x60) = param_1;
      *(undefined8 *)((int)register0x00000020 + 8) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + 0x10) = in_XMM15_Qb;
      *(undefined1 **)((int)register0x00000020 + -0x200) =
           (undefined1 *)((int)register0x00000020 + -8);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808a2f;
      func_0x00465630();
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808a57;
      func_0x00465630();
      uVar2 = *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808a65;
      func_0x00808e80();
      *(undefined8 *)((int)register0x00000020 + -0x60) =
           *(undefined8 *)((int)register0x00000020 + -0x1f0);
      *(undefined8 *)((int)register0x00000020 + -0x200) = uVar2;
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808a8f;
      func_0x0046599a();
      *(undefined8 *)((int)register0x00000020 + -0xb8) =
           *(undefined8 *)((int)register0x00000020 + -0x60);
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808acf;
      cVar4 = func_0x0046599a();
      if (cVar4 != '\0') {
        *(undefined8 *)((int)register0x00000020 + 8) =
             *(undefined8 *)((int)register0x00000020 + -0xb8);
        *(undefined8 *)((int)register0x00000020 + -0x200) =
             *(undefined8 *)((int)register0x00000020 + -0x200);
        *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808d52;
        func_0x0046599a();
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808b0f;
      func_0x00465630();
      uVar2 = *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808b32;
      func_0x00808e80(*(undefined8 *)((int)register0x00000020 + 0x60),
                      *(undefined8 *)((int)register0x00000020 + 0x68),
                      *(undefined8 *)((int)register0x00000020 + 0x70),0);
      *(undefined8 *)((int)register0x00000020 + -0x60) =
           *(undefined8 *)((int)register0x00000020 + -0x1f0);
      *(undefined8 *)((int)register0x00000020 + -0x200) = uVar2;
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808b5a;
      func_0x0046599a();
      *(undefined8 *)((int)register0x00000020 + -0x110) =
           *(undefined8 *)((int)register0x00000020 + -0x60);
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808b8f;
      cVar4 = func_0x0046599a();
      if (cVar4 != '\0') {
        *(undefined8 *)((int)register0x00000020 + 8) =
             *(undefined8 *)((int)register0x00000020 + -0x110);
        *(undefined8 *)((int)register0x00000020 + -0x200) =
             *(undefined8 *)((int)register0x00000020 + -0x200);
        *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808d0f;
        func_0x0046599a();
        return;
      }
      *(undefined8 *)((int)register0x00000020 + -0x60) = in_XMM15_Qa;
      *(undefined8 *)((int)register0x00000020 + -0x58) = in_XMM15_Qb;
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808bcf;
      func_0x00465630();
      uVar2 = *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808bf5;
      func_0x00808e80(*(undefined8 *)((int)register0x00000020 + 0x60),
                      *(undefined8 *)((int)register0x00000020 + 0x68),
                      *(undefined8 *)((int)register0x00000020 + 0x70),4);
      *(undefined8 *)((int)register0x00000020 + -0x60) =
           *(undefined8 *)((int)register0x00000020 + -0x1f0);
      *(undefined8 *)((int)register0x00000020 + -0x200) = uVar2;
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808c2f;
      func_0x0046599a();
      *(undefined8 *)((int)register0x00000020 + -0x168) =
           *(undefined8 *)((int)register0x00000020 + -0x60);
      *(undefined8 *)((int)register0x00000020 + -0x200) =
           *(undefined8 *)((int)register0x00000020 + -0x200);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808c6f;
      func_0x0046599a();
      unaff_RBP = *(undefined8 *)((int)register0x00000020 + -0x200);
      uVar6 = *(uint *)((int)register0x00000020 + 0x68);
      if (0x40 < (int)uVar6) {
        uVar6 = 0x40;
      }
      if (uVar6 <= *(uint *)((int)register0x00000020 + 0x70)) {
        *(uint *)((int)register0x00000020 + -0x178) = uVar6;
        iVar7 = uVar6 << 1;
        *(int *)((int)register0x00000020 + -0x170) = iVar7;
        *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808cbb;
        iVar5 = func_0x0044af40(&UNK_00c42ea0,iVar7,iVar7);
        iVar7 = *(int *)((int)register0x00000020 + -0x178);
        uVar6 = *(uint *)((int)register0x00000020 + -0x170);
        iVar3 = *(int *)((int)register0x00000020 + 0x60);
        iVar8 = 0;
        uVar10 = 0;
        while( true ) {
          if (iVar7 <= iVar8) {
            *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808dc5;
            auVar11 = func_0x0044ee40(0,iVar5,uVar6);
            *(undefined1 (*) [16])((int)register0x00000020 + -0x128) = auVar11;
            *(undefined8 *)((int)register0x00000020 + 8) =
                 *(undefined8 *)((int)register0x00000020 + -0x168);
            *(undefined8 *)((int)register0x00000020 + -0x200) = unaff_RBP;
            *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808e0f;
            func_0x0046599a();
            return;
          }
          bVar1 = *(byte *)(iVar3 + iVar8);
          if (uVar6 <= uVar10) goto LAB_00808e2e;
          *(undefined *)(iVar5 + uVar10) = (&UNK_00cde343)[bVar1 >> 4];
          if (uVar6 <= uVar10 + 1) break;
          *(undefined *)(uVar10 + 1 + iVar5) = (&UNK_00cde343)[bVar1 & 0xf];
          iVar8 = iVar8 + 1;
          uVar10 = uVar10 + 2;
        }
        *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808e2e;
        func_0x00465340(uVar10 + 1,iVar8,uVar6);
        iVar8 = extraout_RBX;
        uVar10 = extraout_RDI;
LAB_00808e2e:
        *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808e39;
        func_0x00465340(uVar10,iVar8,uVar6);
      }
      puVar9 = (undefined1 *)((int)register0x00000020 + -0x1f0);
      *(undefined8 *)((int)register0x00000020 + -0x1f8) = 0x808e3e;
      func_0x004653c0();
      param_1 = extraout_RAX;
      param_3 = extraout_RCX;
      param_2 = extraout_RBX_00;
    }
    *(undefined8 *)(puVar9 + 0x60) = param_1;
    *(undefined8 *)(puVar9 + 0x68) = param_2;
    *(undefined8 *)(puVar9 + 0x70) = param_3;
    *(undefined8 *)(puVar9 + -8) = 0x808e53;
    func_0x00462c60();
    param_1 = *(undefined8 *)(puVar9 + 0x60);
    param_2 = *(undefined8 *)(puVar9 + 0x68);
    param_3 = *(undefined8 *)(puVar9 + 0x70);
    register0x00000020 = (BADSPACEBASE *)puVar9;
  } while( true );
}

