// This file can be included several times.

#ifndef CONFIG_DOMAIN
#error "CONFIG_DOMAIN macro not defined"
#define CONFIG_DOMAIN(Name, ConfigPath, HasVars) ;
#endif

CONFIG_DOMAIN(DDNET, "settings_ddnet.cfg", true)
CONFIG_DOMAIN(TCLIENT, "settings_waesta.cfg", true)
CONFIG_DOMAIN(TCLIENTPROFILES, "waesta_profiles.cfg", false)
CONFIG_DOMAIN(TCLIENTCHATBINDS, "waesta_chatbinds.cfg", false)
CONFIG_DOMAIN(TCLIENTWARLIST, "waesta_warlist.cfg", false)
