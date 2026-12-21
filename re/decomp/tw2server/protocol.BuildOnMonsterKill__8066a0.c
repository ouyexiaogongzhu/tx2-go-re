
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_8066a0(undefined4 param_1,undefined4 param_2,undefined8 param_3,undefined8 param_4)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_c;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  uStack_c = param_2;
  func_803bc0(tx2_internal_config_AvatarOnMonsterKillMsgID,param_1,
              _tx2_internal_config_AvatarOnMonsterKillSubIdx,&uStack_c,4,4,param_3,param_4);
  return;
}

