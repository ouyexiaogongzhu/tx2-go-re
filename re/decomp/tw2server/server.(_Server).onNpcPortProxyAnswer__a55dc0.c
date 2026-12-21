
void func_a55dc0(undefined8 *param_1,int param_2,undefined8 param_3,undefined4 param_4,
                undefined8 param_5,undefined8 param_6,undefined8 param_7)

{
  sdword *psVar1;
  int iVar2;
  int unaff_R14;
  undefined1 auVar3 [16];
  undefined8 *puStack0000000000000008;
  int iStack0000000000000010;
  undefined8 uStack0000000000000028;
  undefined8 uStack0000000000000030;
  undefined8 uStack0000000000000038;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined *puStack_68;
  undefined8 uStack_60;
  undefined *puStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  undefined8 uStack_40;
  undefined *puStack_38;
  undefined8 uStack_30;
  undefined *puStack_28;
  undefined8 uStack_20;
  undefined *puStack_18;
  undefined8 uStack_10;
  
  puStack0000000000000008 = param_1;
  iStack0000000000000010 = param_2;
  uStack0000000000000028 = param_5;
  uStack0000000000000030 = param_6;
  uStack0000000000000038 = param_7;
  while (&puStack_48 <= *(undefined ***)(unaff_R14 + 0x10)) {
    func_0x00462c60();
  }
  iVar2 = func_0x00afa140(param_3);
  if (iVar2 == 0) {
    uStack_40 = func_0x0040ab00(param_3);
    puStack_48 = &UNK_00c42360;
    uStack_30 = func_0x0040aa80(param_4);
    puStack_38 = &UNK_00c423e0;
    uStack_20 = func_0x0040ab00(uStack0000000000000030);
    puStack_28 = &UNK_00c42360;
    uStack_10 = func_0x0040ab80(*(undefined8 *)(iStack0000000000000010 + 0xc0),
                                *(undefined8 *)(iStack0000000000000010 + 200));
    puStack_18 = &UNK_00c42c20;
    auVar3 = func_0x004cc9c0(&UNK_00d3c0c0,0x66,&puStack_48,4,4);
    func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
    return;
  }
  if (((*(int *)(iVar2 + 0x10) == 9) && (**(int **)(iVar2 + 8) == -0x441b7e7f165f431c)) &&
     ((char)(*(int **)(iVar2 + 8))[1] == -0x67)) {
    psVar1 = *(sdword **)(iVar2 + 0x40);
    if (((*(int *)(iVar2 + 0x48) == 6) &&
        (((*psVar1 == -0x1968731b && ((short)psVar1[1] == -0x686a)) ||
         ((*psVar1 == -0x1968721b && ((short)psVar1[1] == -0x686a)))))) ||
       (((*(int *)(iVar2 + 0x48) == 6 && (*psVar1 == -0x19555b1b)) && ((short)psVar1[1] == -0x686a))
       )) {
      func_0x00a56100(puStack0000000000000008,iStack0000000000000010,iVar2,param_4,
                      uStack0000000000000028,uStack0000000000000030,uStack0000000000000038);
      return;
    }
  }
  uStack_70 = func_0x0040ab00(param_3);
  puStack_78 = &UNK_00c42360;
  uStack_60 = func_0x0040ab80(*(undefined8 *)(iVar2 + 0x40),*(undefined8 *)(iVar2 + 0x48));
  puStack_68 = &UNK_00c42c20;
  uStack_50 = func_0x0040aa80(param_4);
  puStack_58 = &UNK_00c423e0;
  auVar3 = func_0x004cc9c0(&UNK_00d38479,0x60,&puStack_78,3,3);
  func_0x00530e00(*puStack0000000000000008,auVar3._0_8_,auVar3._8_8_);
  return;
}

