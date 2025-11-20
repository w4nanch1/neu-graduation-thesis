;; Auto-generated. Do not edit!


(when (boundp 'gm6020_can::MotorMessage)
  (if (not (find-package "GM6020_CAN"))
    (make-package "GM6020_CAN"))
  (shadow 'MotorMessage (find-package "GM6020_CAN")))
(unless (find-package "GM6020_CAN::MOTORMESSAGE")
  (make-package "GM6020_CAN::MOTORMESSAGE"))

(in-package "ROS")
;;//! \htmlinclude MotorMessage.msg.html


(defclass gm6020_can::MotorMessage
  :super ros::object
  :slots (_angle _direction ))

(defmethod gm6020_can::MotorMessage
  (:init
   (&key
    ((:angle __angle) 0.0)
    ((:direction __direction) nil)
    )
   (send-super :init)
   (setq _angle (float __angle))
   (setq _direction __direction)
   self)
  (:angle
   (&optional __angle)
   (if __angle (setq _angle __angle)) _angle)
  (:direction
   (&optional (__direction :null))
   (if (not (eq __direction :null)) (setq _direction __direction)) _direction)
  (:serialization-length
   ()
   (+
    ;; float32 _angle
    4
    ;; bool _direction
    1
    ))
  (:serialize
   (&optional strm)
   (let ((s (if strm strm
              (make-string-output-stream (send self :serialization-length)))))
     ;; float32 _angle
       (sys::poke _angle (send s :buffer) (send s :count) :float) (incf (stream-count s) 4)
     ;; bool _direction
       (if _direction (write-byte -1 s) (write-byte 0 s))
     ;;
     (if (null strm) (get-output-stream-string s))))
  (:deserialize
   (buf &optional (ptr- 0))
   ;; float32 _angle
     (setq _angle (sys::peek buf ptr- :float)) (incf ptr- 4)
   ;; bool _direction
     (setq _direction (not (= 0 (sys::peek buf ptr- :char)))) (incf ptr- 1)
   ;;
   self)
  )

(setf (get gm6020_can::MotorMessage :md5sum-) "2c7083ac0cd9749a11a6d1b14ecef597")
(setf (get gm6020_can::MotorMessage :datatype-) "gm6020_can/MotorMessage")
(setf (get gm6020_can::MotorMessage :definition-)
      "float32 angle
bool direction

")



(provide :gm6020_can/MotorMessage "2c7083ac0cd9749a11a6d1b14ecef597")


