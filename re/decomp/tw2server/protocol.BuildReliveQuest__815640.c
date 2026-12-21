
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_815640(undefined4 param_1,undefined4 param_2,undefined2 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_e;
  undefined2 uStack_a;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  uStack_e = param_2;
  uStack_a = param_3;
  func_803bc0(tx2_internal_config_AvatarReliveQuestMsgID,param_1,
              _tx2_internal_config_AvatarReliveQuestSubIdx,&uStack_e,6,6,param_4,param_5);
  return;
}

