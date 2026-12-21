
void func_814020(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined8 param_4,
                undefined8 param_5)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  _uStack_10 = CONCAT44(param_3,param_2);
  func_803a60(tx2_internal_config_AvatarServerTimeMsgID,param_1,&uStack_10,8,8,param_4,param_5);
  return;
}

