
(cl:in-package :asdf)

(defsystem "data_process-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils :std_msgs-msg
)
  :components ((:file "_package")
    (:file "MotorMessage" :depends-on ("_package_MotorMessage"))
    (:file "_package_MotorMessage" :depends-on ("_package"))
    (:file "PandarPacket" :depends-on ("_package_PandarPacket"))
    (:file "_package_PandarPacket" :depends-on ("_package"))
    (:file "PandarScan" :depends-on ("_package_PandarScan"))
    (:file "_package_PandarScan" :depends-on ("_package"))
  ))