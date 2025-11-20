; Auto-generated. Do not edit!


(cl:in-package robomaster_gm6020_ros-msg)


;//! \htmlinclude MotorMessage.msg.html

(cl:defclass <MotorMessage> (roslisp-msg-protocol:ros-message)
  ((angle
    :reader angle
    :initarg :angle
    :type cl:float
    :initform 0.0)
   (direction
    :reader direction
    :initarg :direction
    :type cl:boolean
    :initform cl:nil))
)

(cl:defclass MotorMessage (<MotorMessage>)
  ())

(cl:defmethod cl:initialize-instance :after ((m <MotorMessage>) cl:&rest args)
  (cl:declare (cl:ignorable args))
  (cl:unless (cl:typep m 'MotorMessage)
    (roslisp-msg-protocol:msg-deprecation-warning "using old message class name robomaster_gm6020_ros-msg:<MotorMessage> is deprecated: use robomaster_gm6020_ros-msg:MotorMessage instead.")))

(cl:ensure-generic-function 'angle-val :lambda-list '(m))
(cl:defmethod angle-val ((m <MotorMessage>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader robomaster_gm6020_ros-msg:angle-val is deprecated.  Use robomaster_gm6020_ros-msg:angle instead.")
  (angle m))

(cl:ensure-generic-function 'direction-val :lambda-list '(m))
(cl:defmethod direction-val ((m <MotorMessage>))
  (roslisp-msg-protocol:msg-deprecation-warning "Using old-style slot reader robomaster_gm6020_ros-msg:direction-val is deprecated.  Use robomaster_gm6020_ros-msg:direction instead.")
  (direction m))
(cl:defmethod roslisp-msg-protocol:serialize ((msg <MotorMessage>) ostream)
  "Serializes a message object of type '<MotorMessage>"
  (cl:let ((bits (roslisp-utils:encode-single-float-bits (cl:slot-value msg 'angle))))
    (cl:write-byte (cl:ldb (cl:byte 8 0) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 8) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 16) bits) ostream)
    (cl:write-byte (cl:ldb (cl:byte 8 24) bits) ostream))
  (cl:write-byte (cl:ldb (cl:byte 8 0) (cl:if (cl:slot-value msg 'direction) 1 0)) ostream)
)
(cl:defmethod roslisp-msg-protocol:deserialize ((msg <MotorMessage>) istream)
  "Deserializes a message object of type '<MotorMessage>"
    (cl:let ((bits 0))
      (cl:setf (cl:ldb (cl:byte 8 0) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 8) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 16) bits) (cl:read-byte istream))
      (cl:setf (cl:ldb (cl:byte 8 24) bits) (cl:read-byte istream))
    (cl:setf (cl:slot-value msg 'angle) (roslisp-utils:decode-single-float-bits bits)))
    (cl:setf (cl:slot-value msg 'direction) (cl:not (cl:zerop (cl:read-byte istream))))
  msg
)
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql '<MotorMessage>)))
  "Returns string type for a message object of type '<MotorMessage>"
  "robomaster_gm6020_ros/MotorMessage")
(cl:defmethod roslisp-msg-protocol:ros-datatype ((msg (cl:eql 'MotorMessage)))
  "Returns string type for a message object of type 'MotorMessage"
  "robomaster_gm6020_ros/MotorMessage")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql '<MotorMessage>)))
  "Returns md5sum for a message object of type '<MotorMessage>"
  "2c7083ac0cd9749a11a6d1b14ecef597")
(cl:defmethod roslisp-msg-protocol:md5sum ((type (cl:eql 'MotorMessage)))
  "Returns md5sum for a message object of type 'MotorMessage"
  "2c7083ac0cd9749a11a6d1b14ecef597")
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql '<MotorMessage>)))
  "Returns full string definition for message of type '<MotorMessage>"
  (cl:format cl:nil "float32 angle~%bool direction~%~%~%"))
(cl:defmethod roslisp-msg-protocol:message-definition ((type (cl:eql 'MotorMessage)))
  "Returns full string definition for message of type 'MotorMessage"
  (cl:format cl:nil "float32 angle~%bool direction~%~%~%"))
(cl:defmethod roslisp-msg-protocol:serialization-length ((msg <MotorMessage>))
  (cl:+ 0
     4
     1
))
(cl:defmethod roslisp-msg-protocol:ros-message-to-list ((msg <MotorMessage>))
  "Converts a ROS message object to a list"
  (cl:list 'MotorMessage
    (cl:cons ':angle (angle msg))
    (cl:cons ':direction (direction msg))
))
