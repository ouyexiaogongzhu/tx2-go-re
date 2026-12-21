
void func_9b5c80(undefined8 *param_1,undefined8 param_2,int param_3,undefined4 param_4)

{
  int iVar1;
  undefined *puVar2;
  undefined8 uVar3;
  int iVar4;
  int unaff_R14;
  undefined1 auVar5 [16];
  undefined1 uStack0000000000000000;
  undefined8 *puStack0000000000000008;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  while (&uStack0000000000000000 <= *(undefined1 **)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  if (param_3 == 0) {
    uVar3 = 1;
    puVar2 = &UNK_00cd071f;
    iVar1 = 0;
  }
  else {
    puVar2 = *(undefined **)(param_3 + 8);
    uVar3 = *(undefined8 *)(param_3 + 0x10);
    iVar1 = 0;
    for (iVar4 = 0; iVar4 < *(int *)(param_3 + 0xe8); iVar4 = iVar4 + 1) {
      if (*(int *)(*(int *)(param_3 + 0xe0) + iVar4 * 8) != 0) {
        iVar1 = iVar1 + 1;
      }
    }
  }
  uStack_30 = func_0x0040aa80(param_4);
  puStack_38 = &UNK_00c423e0;
  uStack_20 = func_0x0040ab80(puVar2,uVar3);
  puStack_28 = &UNK_00c42c20;
  uStack_10 = func_0x0040ab00(iVar1);
  puStack_18 = &UNK_00c42360;
  auVar5 = func_0x004cc9c0(&UNK_00d35558,0x5c,&puStack_38,3,3);
  func_0x00530e00(*puStack0000000000000008,auVar5._0_8_,auVar5._8_8_);
  return;
}

