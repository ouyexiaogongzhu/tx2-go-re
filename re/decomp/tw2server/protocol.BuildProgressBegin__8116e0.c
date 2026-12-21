
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func_8116e0(double param_1,undefined4 param_2,undefined2 param_3,undefined4 param_4,
                undefined8 param_5,undefined8 param_6)

{
  int unaff_R14;
  undefined1 uStack0000000000000000;
  float fStack_12;
  undefined2 uStack_e;
  undefined2 uStack_c;
  undefined2 uStack_a;
  
  while( true ) {
    if (*(undefined1 **)(unaff_R14 + 0x10) < &uStack0000000000000000) break;
    func_0x00462c60();
  }
  fStack_12 = (float)param_1;
  uStack_c = (undefined2)param_4;
  uStack_a = (undefined2)((dword)param_4 >> 0x10);
  uStack_e = param_3;
  func_803bc0(tx2_internal_config_AvatarProgressBeginMsgID,param_2,
              _tx2_internal_config_AvatarProgressBeginSubIdx,&fStack_12,10,10,param_5,param_6);
  return;
}

