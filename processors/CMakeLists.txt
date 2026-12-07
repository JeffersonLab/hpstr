
# Declare processors module
module( 
    NAME processors
    DEPENDENCIES event processing analysis utils
    EXTERNAL_DEPENDENCIES ROOT LCIO 
)

install(FILES dat/svt_position_2021_v2.csv DESTINATION share/hpstr)
