
(cl:in-package :asdf)

(defsystem "gm6020_can-msg"
  :depends-on (:roslisp-msg-protocol :roslisp-utils )
  :components ((:file "_package")
    (:file "MotorMessage" :depends-on ("_package_MotorMessage"))
    (:file "_package_MotorMessage" :depends-on ("_package"))
  ))