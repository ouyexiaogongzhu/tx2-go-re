
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int func_af56e0(undefined8 *param_1,undefined4 param_2,undefined8 *param_3,undefined8 param_4,
               undefined8 param_5)

{
  int iVar1;
  undefined8 *puVar2;
  char cVar3;
  dword dVar4;
  undefined8 extraout_RAX;
  int *piVar5;
  int iVar6;
  undefined8 extraout_RCX;
  int iVar7;
  undefined8 extraout_RBX;
  undefined8 extraout_RSI;
  undefined8 extraout_RDI;
  undefined8 extraout_RDI_00;
  undefined8 uVar8;
  int unaff_R14;
  undefined1 auVar9 [16];
  undefined1 auVar10 [16];
  undefined8 *puStack0000000000000008;
  undefined8 *puStack0000000000000018;
  undefined8 uStack0000000000000020;
  undefined8 uStack0000000000000028;
  undefined8 in_stack_fffffffffffffeb8;
  undefined4 uVar11;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  int iStack_b8;
  int iStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined *puStack_88;
  undefined8 uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined8 *puStack_68;
  int *piStack_60;
  
  puStack0000000000000008 = param_1;
  puStack0000000000000018 = param_3;
  uStack0000000000000028 = param_5;
  uStack0000000000000020 = param_4;
  while (&uStack_c8 <= *(undefined8 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  auVar9 = func_0x00af5640(puStack0000000000000018);
  iVar7 = auVar9._8_8_;
  uStack_c0 = auVar9._0_8_;
  auVar9 = func_0x004c3000(&UNK_00ce8516,0x15);
  uVar11 = (undefined4)((uint)in_stack_fffffffffffffeb8 >> 0x20);
  if ((auVar9._8_8_ != 1) || (*auVar9._0_8_ != '1')) {
    func_0x004b31a0();
    uStack_c8 = extraout_RAX;
    uStack_90 = extraout_RCX;
    func_0x0046562b();
    func_0x0040f3a0(&UNK_00c59f60,extraout_RSI,&puStack_68);
    while (uVar11 = (undefined4)((uint)in_stack_fffffffffffffeb8 >> 0x20),
          puStack_68 != (undefined8 *)0x0) {
      iStack_b0 = *piStack_60;
      iVar1 = puStack_68[1];
      uStack_a8 = *puStack_68;
      if ((iVar7 != iVar1) || (cVar3 = func_0x004029c0(uStack_a8,uStack_c0), cVar3 == '\0')) {
        puVar2 = *(undefined8 **)(iStack_b0 + 0x20);
        if (puVar2 == (undefined8 *)0x0) {
          dVar4 = 1;
          uVar8 = 0;
        }
        else {
          auVar9 = func_0x00507360(*puVar2,puVar2[1],puVar2[2],puVar2,iVar7);
          uStack_98 = auVar9._0_8_;
          auVar10 = func_0x00507360(*puStack0000000000000018,puStack0000000000000018[1],
                                    puStack0000000000000018[2]);
          if (auVar10._8_8_ == auVar9._8_8_) {
            dVar4 = func_0x004029c0(uStack_98,auVar10._0_8_);
            dVar4 = dVar4 ^ 1;
            uVar8 = extraout_RDI_00;
          }
          else {
            dVar4 = 1;
            uVar8 = extraout_RDI;
          }
        }
        if (((char)dVar4 == '\0') &&
           ((cVar3 = func_0x0081d220(iStack_b0,dVar4,iVar1,uVar8,iVar7), cVar3 != '\0' ||
            (iVar6 = func_0x004b2a40(uStack_c8,extraout_RBX,uStack_90,
                                     *(undefined8 *)(iStack_b0 + 0x80),
                                     *(undefined8 *)(iStack_b0 + 0x88),
                                     *(undefined8 *)(iStack_b0 + 0x90)), 5000000000 < iVar6)))) {
          uStack_a0 = *puStack0000000000000008;
          in_stack_fffffffffffffeb8 = 0;
          auVar9 = func_0x0044ed20(0,&UNK_00cebfb6,0x16,uStack_a8,iVar1,&UNK_00cdad7f,0xd,uStack_c0,
                                   iVar7,&UNK_00cff2f0,0x22);
          func_0x00530e00(uStack_a0,auVar9._0_8_,auVar9._8_8_);
          func_0x00af6200(puStack0000000000000008,uStack_a8,iVar1);
        }
      }
      func_0x0040f620(&puStack_68);
    }
  }
  iStack_b8 = func_0x0081d0c0(param_2,*puStack0000000000000008);
  *(int *)(iStack_b8 + 200) = iVar7;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack_b8 + 0xc0) = uStack_c0;
    *(undefined8 **)(iStack_b8 + 0x20) = puStack0000000000000018;
  }
  else {
    func_0x00464fe0(iStack_b8,uStack_c0,iVar7,iStack_b8 + 0xc0);
    iStack_b8 = func_0x00464fc0();
  }
  *(undefined8 *)(iStack_b8 + 0x40) = uStack0000000000000028;
  if (_runtime_writeBarrier == 0) {
    *(undefined8 *)(iStack_b8 + 0x38) = uStack0000000000000020;
  }
  else {
    func_0x00465000();
  }
  func_0x00af6200(puStack0000000000000008);
  auVar9 = func_0x00412b60(&UNK_00c59f60,puStack0000000000000008[0x15],uStack_c0,iVar7);
  piVar5 = auVar9._0_8_;
  if (_runtime_writeBarrier == 0) {
    *piVar5 = iStack_b8;
  }
  else {
    func_0x00464fa0(piVar5,auVar9._8_8_,iStack_b8,piVar5);
  }
  uStack_80 = func_0x0040ab80(uStack_c0,iVar7);
  puStack_88 = &UNK_00c42c20;
  uStack_70 = func_0x0040aa80(param_2);
  puStack_78 = &UNK_00c42e20;
  auVar9 = func_0x004cc9c0(&UNK_00cf660a,0x1c,&puStack_88,2,2);
  func_0x00530e00(*puStack0000000000000008,auVar9._0_8_,auVar9._8_8_);
  if ((undefined8 *)puStack0000000000000008[0x19] != (undefined8 *)0x0) {
    (**(code **)puStack0000000000000008[0x19])
              (uStack_c0,iVar7,*puStack0000000000000018,puStack0000000000000018[1],
               puStack0000000000000018[2],puStack0000000000000018[3],param_2,
               *(undefined8 *)(iStack_b8 + 0x38),*(undefined8 *)(iStack_b8 + 0x40),
               CONCAT44(uVar11,*(undefined4 *)(iStack_b8 + 0x30)));
  }
  return iStack_b8;
}

