
(cl:in-package :asdf)

(defsystem "robomaster_gm6020_ros-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "MotorMessage" :depends-on ("_package_MotorMessage"))
    (:file "_package_MotorMessage" :depends-on ("_package"))
  ))